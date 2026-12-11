// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "deterministic_rng.hpp"
#include "drawn_cube.hpp"
#include "must_have.hpp"

#include <cube/error.hpp>
#include <cube/model/facelet.hpp>
#include <cube/nxn/cube.hpp>
#include <cube/nxn/outside_view.hpp>
#include <cube/nxn/scan_assembly.hpp>
#include <cube/vision/color_resolution.hpp>
#include <cube/vision/direct_scan.hpp>
#include <cube/vision/prepared_frame.hpp>
#include <cube/vision/read_set.hpp>
#include <cube/vision/side_grid.hpp>

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <vector>

// The direct-scan reader on cubes of N x N, N from 2 to 9, drawn
// (drawn_cube.hpp) because no recording of one exists: what the reader does
// with the geometry of a bigger side, and the scan built on it. The sizes of
// gate S0 of docs/nxn-app-plan.md, at the sticker sizes it measures them at
// (tools/scan/s0.cpp has the full sweep).

namespace {

using cube::nxn::NCube;
using cube::solver::Color;
using cube::solver::Face;
using cube::test::Drawing;
using cube::test::Pose;
using cube::vision::SideRead;
using cube::vision::SideScan;

// The drawing of an even light, which the tests name rather than write as an empty braced list.
Drawing even_light() {
    return {};
}

constexpr std::array<Color, 6> kColours = {
    Color::White, Color::Yellow, Color::Green, Color::Blue, Color::Orange, Color::Red,
};

cv::Vec3f lab_of(const cv::Scalar& bgr) {
    const cv::Mat3f source(
        1, 1,
        cv::Vec3f(static_cast<float>(bgr(0)) / 255.0F, static_cast<float>(bgr(1)) / 255.0F,
                  static_cast<float>(bgr(2)) / 255.0F));
    cv::Mat3f lab;
    cv::cvtColor(source, lab, cv::COLOR_BGR2Lab);
    return lab(0, 0);
}

Color nearest_colour(const cv::Vec3f& lab, const Drawing& drawing) {
    Color best = Color::White;
    double best_distance = std::numeric_limits<double>::max();
    for (const Color colour : kColours) {
        const double distance = cv::norm(lab - lab_of(drawing.paint(colour)));
        if (distance < best_distance) {
            best_distance = distance;
            best = colour;
        }
    }
    return best;
}

// A cube drawn at `pitch` pixels a sticker, which for a 640 x 360 frame and a
// cube spanning half its height is 360 / 2 / N.
Pose pose_for(int size, float span_of_height) {
    Pose pose;
    pose.pitch = 360.0F * span_of_height / static_cast<float>(size);
    return pose;
}

// Whether `made` is `truth` or the same cube held another way up: the scan puts
// a side where its centre colour says it goes, so a cube scrambled with middle
// layers comes back in the orientation its centres name.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): the cube made, then the cube it should be
bool is_cube(const NCube& made, const NCube& truth) {
    const cube::nxn::Geometry& geometry = cube::nxn::Geometry::of(truth.size());
    for (std::size_t rotation = 0; rotation < geometry.rotations().size(); ++rotation) {
        NCube held = truth;
        held.apply(geometry.rotation_permutation(rotation));
        if (held == made) {
            return true;
        }
    }
    return false;
}

// Holds the six sides of `cube` up in turn, each in its own place, a random
// quarter-turn and a little turned in its plane, and shaken by a pixel.
// NOLINTBEGIN(bugprone-easily-swappable-parameters)
void show_cube(SideScan& scan, const NCube& cube, unsigned seed, const Drawing& drawing,
               float span_of_height, int frames = 12) {
    // NOLINTEND(bugprone-easily-swappable-parameters)
    std::mt19937 rng(seed);
    std::uniform_real_distribution<float> tilt(-15.0F, 15.0F);
    std::uniform_real_distribution<float> shift(-30.0F, 30.0F);
    std::uniform_real_distribution<float> shake(-1.0F, 1.0F);
    std::array<std::size_t, 6> order = {0, 1, 2, 3, 4, 5};
    // A fixed shuffle of the six: std::shuffle's draws are the library's own.
    for (std::size_t i = order.size() - 1; i > 0; --i) {
        std::swap(order.at(i), order.at(static_cast<std::size_t>(rng() >> 16U) % (i + 1)));
    }
    for (const std::size_t which : order) {
        std::vector<Color> stickers =
            cube::nxn::outside_view(cube, cube::solver::kAllFaces.at(which));
        for (auto turns = static_cast<std::uint32_t>(rng() >> 30U); turns > 0; --turns) {
            stickers = cube::test::turned_clockwise(stickers);
        }
        Pose pose = pose_for(cube.size(), span_of_height);
        pose.centre = {320.0F + shift(rng), 180.0F + (shift(rng) / 2.0F)};
        pose.degrees = tilt(rng);
        for (int frame = 0; frame < frames; ++frame) {
            Pose shaken = pose;
            shaken.centre += cv::Point2f(shake(rng), shake(rng));
            scan.add(cube::vision::read_side(cube::test::draw_side(stickers, shaken, drawing),
                                             cube.size()),
                     33.0F);
        }
        scan.add(std::nullopt);
    }
}

}  // namespace

TEST_CASE(
    "a side of N x N is cells numbered row-major, and a quarter-turn is a permutation of them",
    "[vision][nxn]") {
    using cube::vision::middle_cell;
    using cube::vision::rolled_cell;
    using cube::vision::side_length_of;

    CHECK(side_length_of(9) == 3);
    CHECK(side_length_of(25) == 5);
    CHECK(side_length_of(49) == 7);
    CHECK(side_length_of(4) == 2);
    CHECK(side_length_of(10) == 0);
    CHECK(side_length_of(1) == 0);
    CHECK(middle_cell(3) == 4);
    CHECK(middle_cell(5) == 12);

    for (int size = 2; size <= 9; ++size) {
        CAPTURE(size);
        const auto cells = static_cast<std::size_t>(size) * static_cast<std::size_t>(size);
        for (int roll = 0; roll < 4; ++roll) {
            // A permutation of the cells...
            std::vector<bool> taken(cells, false);
            for (std::size_t cell = 0; cell < cells; ++cell) {
                const std::size_t to = rolled_cell(size, roll, cell);
                REQUIRE(to < cells);
                CHECK_FALSE(taken.at(to));
                taken.at(to) = true;
            }
            // ...which is `roll` applications of the first quarter-turn.
            for (std::size_t cell = 0; cell < cells; ++cell) {
                std::size_t moved = cell;
                for (int i = 0; i < roll; ++i) {
                    moved = rolled_cell(size, 1, moved);
                }
                CHECK(rolled_cell(size, roll, cell) == moved);
            }
        }
        // Four quarter-turns are the identity, and an odd size's middle stays put.
        for (std::size_t cell = 0; cell < cells; ++cell) {
            std::size_t moved = cell;
            for (int i = 0; i < 4; ++i) {
                moved = rolled_cell(size, 1, moved);
            }
            CHECK(moved == cell);
        }
        if (size % 2 == 1) {
            for (int roll = 0; roll < 4; ++roll) {
                CHECK(rolled_cell(size, roll, middle_cell(size)) == middle_cell(size));
            }
        }
    }
}

TEST_CASE("a read set of 25 cells fuses reads turned under a quarter-turn", "[vision][nxn]") {
    using cube::vision::ReadSet;
    using cube::vision::rolled_cell;
    std::mt19937 rng = cube::test::deterministic_rng(5U);
    std::uniform_real_distribution<float> value(0.0F, 100.0F);
    const auto random_read = [&] {
        std::vector<cv::Vec3f> read(25);
        for (cv::Vec3f& cell : read) {
            cell = {value(rng), value(rng), value(rng)};
        }
        return read;
    };
    for (int roll = 0; roll < 4; ++roll) {
        ReadSet kept;
        ReadSet other;
        std::vector<std::vector<cv::Vec3f>> all;
        for (int i = 0; i < 9; ++i) {
            all.push_back(random_read());
            kept.add(all.back());
        }
        for (int i = 0; i < 12; ++i) {
            const std::vector<cv::Vec3f> read = random_read();
            other.add(read);
            std::vector<cv::Vec3f> turned(25);
            for (std::size_t cell = 0; cell < 25; ++cell) {
                turned.at(cell) = read.at(rolled_cell(5, roll, cell));
            }
            all.push_back(turned);
        }
        kept.absorb(other, roll);
        REQUIRE(kept.size() == all.size());
        const std::vector<cv::Vec3f> fused = kept.median();
        REQUIRE(fused.size() == 25);
        for (std::size_t cell = 0; cell < 25; ++cell) {
            for (int channel = 0; channel < 3; ++channel) {
                std::vector<float> values;
                values.reserve(all.size());
                for (const auto& read : all) {
                    values.push_back(read.at(cell)(channel));
                }
                std::ranges::sort(values);
                const float median = values.at(values.size() / 2);  // an odd count
                REQUIRE(fused.at(cell)(channel) == median);
            }
        }
    }
}

TEST_CASE("the reader finds the lattice of a 5x5 and a 7x7, and every sticker's colour",
          "[vision][nxn]") {
    for (const int size : {5, 7}) {
        CAPTURE(size);
        const NCube cube = cube::nxn::random_scramble({.size = size, .seed = 4, .moves = 60});
        const Drawing drawing;
        const std::vector<Color> stickers = cube::nxn::outside_view(cube, Face::F);

        for (const float degrees : {0.0F, -18.0F, 17.0F}) {
            for (const float squash : {1.0F, 0.93F}) {
                CAPTURE(degrees, squash);
                Pose pose = pose_for(size, 0.55F);
                pose.degrees = degrees;
                pose.squash = squash;
                pose.centre = {300.0F, 190.0F};
                const cv::Mat frame = cube::test::draw_side(stickers, pose, drawing);

                const std::optional<SideRead> found = cube::vision::read_side(frame, size);
                const SideRead& read = cube::test::must_have(found);
                CHECK(read.size == size);
                REQUIRE(read.lab.size() == stickers.size());
                REQUIRE(read.centres.size() == stickers.size());
                CHECK(read.stickers_found == size * size);
                CHECK(read.pitch == Catch::Approx(pose.pitch).epsilon(0.08));
                const auto n = static_cast<std::size_t>(size);
                for (std::size_t i = 0; i < stickers.size(); ++i) {
                    CHECK(nearest_colour(read.lab.at(i), drawing) == stickers.at(i));
                    // Where the drawing put it, to a fraction of a sticker.
                    const std::size_t at_row = i / n;
                    const std::size_t at_column = i % n;
                    const float column =
                        static_cast<float>(at_column) - (0.5F * static_cast<float>(size - 1));
                    const float row =
                        static_cast<float>(at_row) - (0.5F * static_cast<float>(size - 1));
                    const cv::Point2f want = cube::test::place(pose, column, row);
                    CHECK(cv::norm(read.centres.at(i) - want) <
                          static_cast<double>(0.2F * pose.pitch));
                }
            }
        }
    }
}

TEST_CASE("a side is read at the size it is asked for and no other", "[vision][nxn]") {
    const NCube five = cube::nxn::random_scramble({.size = 5, .seed = 2, .moves = 40});
    const cv::Mat frame = cube::test::draw_side(cube::nxn::outside_view(five, Face::U),
                                                pose_for(5, 0.55F), Drawing{});
    CHECK(cube::vision::read_side(frame, 5).has_value());
    // Nine of its twenty-five stickers are not a 3x3's lattice, and a 7x7
    // wants more stickers than there are.
    CHECK_FALSE(cube::vision::read_side(frame, 7).has_value());
    CHECK_FALSE(cube::vision::read_side(frame, 1).has_value());
    CHECK_FALSE(cube::vision::read_side(frame, 10).has_value());
}

namespace {

// The width a frame is worked at for a cube of `size`, and the scale back to the frame's own.
struct Worked {
    int width = 0;
    float scale = 0.0F;
};

Worked worked_at(const cv::Mat& frame, int size) {
    const std::optional<cube::vision::PreparedFrame> prepared =
        cube::vision::prepare_frame(frame, size);
    const cube::vision::PreparedFrame& made = cube::test::must_have(prepared);
    return {.width = made.working.cols, .scale = made.scale};
}

}  // namespace

TEST_CASE("a frame is worked at more width for a bigger cube, and read the same where it is not",
          "[vision][nxn]") {
    const cv::Mat wide(720, 1280, CV_8UC3, cv::Scalar(90, 90, 90));
    CHECK(worked_at(wide, 3).width == 640);
    CHECK(worked_at(wide, 5).width == 960);
    CHECK(worked_at(wide, 7).width == 1280);
    CHECK(worked_at(wide, 7).scale == Catch::Approx(1.0F));
    // The default is a 3x3's.
    CHECK(cube::test::must_have(cube::vision::prepare_frame(wide)).working.cols == 640);
    // A frame that is already no wider is read as it is.
    const cv::Mat narrow(360, 640, CV_8UC3, cv::Scalar(90, 90, 90));
    CHECK(worked_at(narrow, 7).width == 640);
}

TEST_CASE("steadiness is judged in sticker spacings, so a small sticker is held to a smaller shake",
          "[vision][nxn]") {
    for (const int size : {3, 5, 7}) {
        CAPTURE(size);
        SideRead read;
        read.size = size;
        const auto cells = static_cast<std::size_t>(size) * static_cast<std::size_t>(size);
        read.centres.assign(cells, {100.0F, 100.0F});
        read.lab.assign(cells, cv::Vec3f{50.0F, 0.0F, 0.0F});
        read.found.assign(cells, true);
        // An odd size's middle sticker is the point that is watched.
        read.centres.at(cube::vision::middle_cell(size)) = {200.0F, 120.0F};
        read.pitch = 40.0F * 3.0F / static_cast<float>(size);

        const float limit = cube::vision::kSteadyFraction * read.pitch;
        CHECK(cube::vision::steady_point(read) == cv::Point2f(200.0F, 120.0F));
        CHECK(cube::vision::held_still(read, {200.0F + (0.8F * limit), 120.0F}));
        CHECK_FALSE(cube::vision::held_still(read, {200.0F + (1.2F * limit), 120.0F}));
    }
    // An even size has no middle sticker: it is the middle of the four.
    SideRead even;
    even.size = 4;
    even.centres.assign(16, {0.0F, 0.0F});
    even.centres.at(5) = {10.0F, 10.0F};
    even.centres.at(6) = {20.0F, 10.0F};
    even.centres.at(9) = {10.0F, 20.0F};
    even.centres.at(10) = {20.0F, 20.0F};
    CHECK(cube::vision::steady_point(even) == cv::Point2f(15.0F, 15.0F));
}

TEST_CASE("six sides of a 5x5 and a 7x7 are read into the cube they came from", "[vision][nxn]") {
    for (const int size : {5, 7}) {
        CAPTURE(size);
        const NCube cube = cube::nxn::random_scramble(
            {.size = size, .seed = static_cast<unsigned>(10 + size), .moves = 20 * size});
        SideScan scan(size);
        REQUIRE(scan.size() == size);
        show_cube(scan, cube, 77U, even_light(), 0.6F);

        REQUIRE(scan.sides().size() == 6);
        for (const SideScan::Side& side : scan.sides()) {
            CHECK(side.lab.size() == static_cast<std::size_t>(size * size));
            CHECK(side.reads >= SideScan::kMinReads);
        }
        const auto made = scan.scanned_n();
        REQUIRE(made.has_value());
        CHECK(is_cube(made->cube, cube));
        CHECK(made->cube.size() == size);
        REQUIRE(scan.cube_n().has_value());
        CHECK(*scan.cube_n() == made->cube);

        // The 3x3's answers are the 3x3's: nothing there for another size.
        CHECK_FALSE(scan.scanned().has_value());
        CHECK_FALSE(scan.cube().has_value());

        // Every sticker was given its right name.
        const cube::vision::ScanDiagnosis diagnosis = scan.diagnose();
        const auto& naming = cube::test::must_have(diagnosis.naming);
        const auto& assembly = cube::test::must_have(diagnosis.assembly);
        REQUIRE(diagnosis.result_n.has_value());
        CHECK(assembly.path == cube::vision::AssemblyPath::single_candidate);
        for (const auto& face : naming.faces) {
            CHECK(face.size() == static_cast<std::size_t>(size * size));
        }
    }
}

TEST_CASE("a 5x5 is read in a warm lamp's light, where red and orange are 16 Lab apart",
          "[vision][nxn]") {
    const NCube cube = cube::nxn::random_scramble({.size = 5, .seed = 31, .moves = 100});
    SideScan scan(5);
    show_cube(scan, cube, 9U, cube::test::warm_lamp_drawing(), 0.65F);
    const auto made = scan.scanned_n();
    REQUIRE(made.has_value());
    CHECK(is_cube(made->cube, cube));
}

TEST_CASE("a 3x3 scanned as a size-3 scan has the same cube from both answers", "[vision][nxn]") {
    const NCube cube = cube::nxn::random_scramble({.size = 3, .seed = 5, .moves = 25});
    // A scramble of outer turns keeps the centres where the scheme puts them.
    SideScan scan(3);
    show_cube(scan, cube, 3U, even_light(), 0.5F);
    const auto three = scan.scanned();
    const auto any = scan.scanned_n();
    if (three.has_value()) {
        REQUIRE(any.has_value());
        CHECK(NCube::from_cube3(three->cube) == any->cube);
        CHECK(three->cast == any->cast);
    } else {
        // Six flat sides that make several cubes: the same verdict twice.
        REQUIRE_FALSE(any.has_value());
        CHECK(three.error() == any.error());
    }
}

TEST_CASE("a finger across a sticker of a 5x5 does not stop the side being read", "[vision][nxn]") {
    const NCube cube = cube::nxn::random_scramble({.size = 5, .seed = 6, .moves = 100});
    SideScan scan(5);
    std::mt19937 rng = cube::test::deterministic_rng(5U);
    std::uniform_real_distribution<float> shake(-0.8F, 0.8F);
    for (const Face face : cube::solver::kAllFaces) {
        const std::vector<Color> stickers = cube::nxn::outside_view(cube, face);
        Pose pose = pose_for(5, 0.6F);
        for (int frame = 0; frame < 12; ++frame) {
            Pose shaken = pose;
            shaken.centre += cv::Point2f(shake(rng), shake(rng));
            cv::Mat image = cube::test::draw_side(stickers, shaken, Drawing{});
            // Over a different sticker of the right-hand column each time (a
            // finger comes in from the edge and covers what it reaches).
            cube::test::lay_finger(image, shaken, 4 + (5 * (frame % 5)), 5);
            scan.add(cube::vision::read_side(image, 5), 33.0F);
        }
        scan.add(std::nullopt);
    }
    const auto made = scan.scanned_n();
    REQUIRE(made.has_value());
    CHECK(is_cube(made->cube, cube));
}

TEST_CASE("a finger across a sticker of a 4x4 does not make a second group of its side",
          "[vision][nxn]") {
    // A side with no middle sticker is told from another by its stickers alone, and a
    // finger moving over the right-hand column leaves a sticker or two of each read
    // unlike the side's own colours. That was a group of its own, six times over, and
    // a scan of eight sides on a cube that has six.
    const NCube cube = cube::nxn::random_scramble({.size = 4, .seed = 6, .moves = 120});
    SideScan scan(4);
    std::mt19937 rng = cube::test::deterministic_rng(5U);
    std::uniform_real_distribution<float> shake(-0.8F, 0.8F);
    for (const Face face : cube::solver::kAllFaces) {
        const std::vector<Color> stickers = cube::nxn::outside_view(cube, face);
        Pose pose = pose_for(4, 0.6F);
        for (int frame = 0; frame < 16; ++frame) {
            Pose shaken = pose;
            shaken.centre += cv::Point2f(shake(rng), shake(rng));
            cv::Mat image = cube::test::draw_side(stickers, shaken, even_light());
            cube::test::lay_finger(image, shaken, 3 + (4 * (frame % 4)), 4);
            scan.add(cube::vision::read_side(image, 4), 33.0F);
        }
        scan.add(std::nullopt);
    }
    CHECK(scan.sides().size() == 6);
    const auto made = scan.scanned_n();
    REQUIRE(made.has_value());
    CHECK(is_cube(made->cube, cube));
}

TEST_CASE("a read of another size is not a read of this cube", "[vision][nxn]") {
    const NCube three = cube::nxn::random_scramble({.size = 3, .seed = 8, .moves = 25});
    const cv::Mat frame = cube::test::draw_side(cube::nxn::outside_view(three, Face::F),
                                                pose_for(3, 0.5F), Drawing{});
    const auto read = cube::vision::read_side(frame, 3);
    REQUIRE(read.has_value());
    SideScan five(5);
    for (int i = 0; i < 20; ++i) {
        five.add(read, 33.0F);
    }
    CHECK(five.sides().empty());
    CHECK_FALSE(five.reading());
}

TEST_CASE("an even size is read, named from its corners, and put together", "[vision][nxn]") {
    // A 2x2, 4x4 and 6x6 have no middle sticker: the six colours are found from the 24
    // corner stickers, and the sides laid on the cube by trying where each can go.
    for (const int size : {2, 4, 6}) {
        CAPTURE(size);
        const NCube cube = cube::nxn::random_scramble(
            {.size = size, .seed = static_cast<unsigned>(40 + size), .moves = 30 * size});
        SideScan scan(size);
        show_cube(scan, cube, 17U, even_light(), 0.6F);
        REQUIRE(scan.sides().size() == 6);

        const auto made = scan.scanned_n();
        if (made.has_value()) {
            CHECK(is_cube(made->cube, cube));
        } else {
            // Six flat sides of a 2x2 now and then make two different real cubes.
            CHECK(size == 2);
            CHECK(made.error() == cube::CubeError::ambiguous_scan);
        }

        // No middle to read a white from: the naming is of the colours as they are.
        std::array<cube::vision::CapturedFace, 6> faces{};
        for (std::size_t i = 0; i < 6; ++i) {
            faces.at(i).lab = scan.sides().at(i).lab;
        }
        CHECK_FALSE(cube::vision::find_white_reference(faces).has_value());
        CHECK(cube::vision::resolve_colors(faces).has_value());
    }
}

TEST_CASE("sticker colours are named at any size, exactly N^2 of each", "[vision][nxn]") {
    for (const int size : {2, 3, 4, 5, 6, 7, 8, 9}) {
        CAPTURE(size);
        const NCube cube = cube::nxn::random_scramble({.size = size, .seed = 12, .moves = 50});
        const Drawing drawing;
        std::array<cube::vision::CapturedFace, 6> faces{};
        std::array<std::vector<Color>, 6> truth;
        for (std::size_t side = 0; side < 6; ++side) {
            truth.at(side) = cube::nxn::outside_view(cube, cube::solver::kAllFaces.at(side));
            faces.at(side).lab.clear();
            for (const Color colour : truth.at(side)) {
                faces.at(side).lab.push_back(lab_of(drawing.paint(colour)));
            }
        }
        const auto named = cube::vision::resolve_colors(faces);
        REQUIRE(named.has_value());
        std::array<int, 7> counts{};
        for (std::size_t side = 0; side < 6; ++side) {
            REQUIRE(named->at(side).size() == truth.at(side).size());
            for (const cube::model::Facelet& facelet : named->at(side)) {
                ++counts.at(static_cast<std::size_t>(facelet.color));
            }
        }
        for (std::size_t colour = 1; colour < counts.size(); ++colour) {
            CHECK(counts.at(colour) == size * size);
        }
    }
}

namespace {

// The six colours of the cube in the recorded 4x4 sessions of the evening of 2026-10-17, as
// the last of them measured the six clusters under the lamp: float Lab.
cv::Vec3f evening_lamp_lab(Color colour) {
    switch (colour) {
        case Color::White:
            return {63.0F, 24.2F, 24.3F};
        case Color::Yellow:
            return {59.5F, 22.1F, 54.8F};
        case Color::Red:
            return {31.0F, 52.8F, 37.6F};
        case Color::Orange:
            return {42.8F, 58.1F, 47.4F};
        case Color::Green:
            return {18.8F, -6.2F, 16.0F};
        case Color::Blue:
            return {7.8F, 2.1F, -6.7F};
    }
    return {};
}

float linear_light(float encoded) {
    return encoded <= 0.04045F ? encoded / 12.92F : std::pow((encoded + 0.055F) / 1.055F, 2.4F);
}

float encoded_light(float linear) {
    const float v = std::clamp(linear, 0.0F, 1.0F);
    return v <= 0.0031308F ? v * 12.92F : (1.055F * std::pow(v, 1.0F / 2.4F)) - 0.055F;
}

// That lamp's cube, lit a little differently: a gain on the red, the green and the blue in
// linear light.
Drawing evening_lamp_drawing(const std::array<float, 3>& rgb_gain) {
    Drawing drawing;
    drawing.paint = [rgb_gain](Color colour) {
        const cv::Mat3f lab(1, 1, evening_lamp_lab(colour));
        cv::Mat3f bgr;
        cv::cvtColor(lab, bgr, cv::COLOR_Lab2BGR);
        const cv::Vec3f value = bgr(0, 0);
        std::array<double, 3> lit{};
        for (int channel = 0; channel < 3; ++channel) {
            // OpenCV's channels are blue, green, red; the gain is given red first.
            const float gain = rgb_gain.at(static_cast<std::size_t>(2 - channel));
            lit.at(static_cast<std::size_t>(channel)) =
                255.0 * static_cast<double>(encoded_light(linear_light(value(channel)) * gain));
        }
        return cv::Scalar(lit.at(0), lit.at(1), lit.at(2));
    };
    return drawing;
}

// How the scan renamed the colours of its cube to put them in a standard scheme, if it did.
std::optional<cube::vision::SchemeFix> scheme_fix_of(const SideScan& scan) {
    const cube::vision::ScanDiagnosis diagnosis = scan.diagnose();
    return cube::test::must_have(diagnosis.assembly).scheme_fix;
}

// The renaming that exchanges red and orange and keeps every other name.
std::array<Color, 6> red_and_orange_exchanged() {
    std::array<Color, 6> to{};
    for (std::size_t colour = 0; colour < to.size(); ++colour) {
        to.at(colour) = static_cast<Color>(colour);
    }
    to.at(static_cast<std::size_t>(Color::Red)) = Color::Orange;
    to.at(static_cast<std::size_t>(Color::Orange)) = Color::Red;
    return to;
}

}  // namespace

TEST_CASE(
    "an even size is read with red and orange the right way round when the palette would "
    "trade them",
    "[vision][nxn]") {
    // The cube of the recorded 4x4 sessions, lit with less green than it was. Its red and its
    // orange are a few Lab units from trading names in the palette's eyes (the margin over those
    // sessions fell from 24 to 2 through the evening, and sessions replayed with less green
    // came out with every red sticker orange), the white and yellow read orange by hue and so
    // leave the naming nothing to go on, and an even size has no centres to catch the trade.
    // What does is the cube itself: the trade makes a mirror image of the cube in the hand.
    const Drawing lamp = evening_lamp_drawing({1.0F, 0.65F, 1.0F});
    std::size_t renamed = 0;
    std::size_t scans = 0;
    for (const int size : {4, 6}) {
        for (unsigned seed = 1; seed <= 6; ++seed) {
            CAPTURE(size, seed);
            const NCube cube =
                cube::nxn::random_scramble({.size = size, .seed = 200 + seed, .moves = 30 * size});
            SideScan scan(size);
            show_cube(scan, cube, seed, lamp, 0.6F);
            const auto made = scan.scanned_n();
            REQUIRE(made.has_value());
            CHECK(is_cube(made->cube, cube));
            ++scans;
            if (const auto fix = scheme_fix_of(scan); fix.has_value()) {
                ++renamed;
                // Red and orange traded, and no other colour touched...
                CHECK(fix->renamed_to == red_and_orange_exchanged());
                // ...by a choice with room to spare: the next best renaming that makes a
                // standard scheme costs 35 Lab more here, where the call between red and
                // orange alone was a margin of about 1.
                CHECK(fix->runner_up_cost - fix->cost > 15.0F);
            }
        }
    }
    // The case means what it says only if the naming did trade them, and it was put right.
    WARN("renamed " << renamed << " of " << scans);
    CHECK(renamed > 0);
}

TEST_CASE("a scan whose naming already makes a standard scheme is not renamed", "[vision][nxn]") {
    // In even light, in the lamp as it was recorded, and at odd sizes (whose centres pin the
    // names, so the naming is repaired by trading them) nothing is changed.
    for (const int size : {4, 5, 6}) {
        for (const Drawing& drawing : {even_light(), evening_lamp_drawing({1.0F, 1.0F, 1.0F})}) {
            CAPTURE(size);
            const NCube cube =
                cube::nxn::random_scramble({.size = size, .seed = 300U, .moves = 30 * size});
            SideScan scan(size);
            show_cube(scan, cube, 5U, drawing, 0.6F);
            const auto made = scan.scanned_n();
            REQUIRE(made.has_value());
            CHECK(is_cube(made->cube, cube));
            CHECK_FALSE(scheme_fix_of(scan).has_value());
        }
    }
}

TEST_CASE("the cubes a 2x2's six sides could be are listed, mirror images left out",
          "[vision][nxn][candidates]") {
    // A solved 2x2 fits its six sides many ways: as mirror images, with other colours
    // opposite one another, and as itself turned about the first side shown. Only the last
    // are cubes, and they are all one cube.
    const auto made_solved = NCube::solved(2);
    REQUIRE(made_solved.has_value());
    const NCube& solved = *made_solved;
    SideScan scan(2);
    CHECK(scan.candidates().empty());
    show_cube(scan, solved, 1U, even_light(), 0.6F);
    REQUIRE(scan.sides().size() == 6);
    const auto before = scan.scanned_n();
    REQUIRE(before.has_value());
    CHECK(is_cube(before->cube, solved));

    const std::vector<NCube> cubes = scan.candidates();
    CHECK(cubes.size() > 1);
    for (const NCube& made : cubes) {
        // A mirror image of the solved cube is no way of holding it.
        CHECK(is_cube(made, solved));
    }
    // Asking changes nothing about the scan.
    const auto after = scan.scanned_n();
    REQUIRE(after.has_value());
    CHECK(after->cube == before->cube);
}

namespace {

// The six sides of a 2x2 as the camera is shown them: in an order and each a quarter-turn
// of `seed`'s choosing.
using HeldUp = std::array<std::vector<Color>, 6>;

HeldUp sides_held_up(const NCube& cube, unsigned seed) {
    std::mt19937 rng(seed);
    std::array<std::size_t, 6> order = {0, 1, 2, 3, 4, 5};
    for (std::size_t i = order.size() - 1; i > 0; --i) {
        std::swap(order.at(i), order.at(static_cast<std::size_t>(rng() >> 16U) % (i + 1)));
    }
    HeldUp held;
    for (std::size_t i = 0; i < held.size(); ++i) {
        held.at(i) = cube::nxn::outside_view(cube, cube::solver::kAllFaces.at(order.at(i)));
        for (auto turns = static_cast<std::uint32_t>(rng() >> 30U); turns > 0; --turns) {
            held.at(i) = cube::test::turned_clockwise(held.at(i));
        }
    }
    return held;
}

// What the reader would measure of each of those stickers in the light of `drawing`.
using Measured = std::array<std::vector<cv::Vec3f>, 6>;

Measured measured_in(const HeldUp& held, const Drawing& drawing) {
    Measured measured;
    for (std::size_t side = 0; side < held.size(); ++side) {
        for (const Color colour : held.at(side)) {
            measured.at(side).push_back(lab_of(drawing.paint(colour)));
        }
    }
    return measured;
}

// A scan of those six sides, handed the reads themselves: no pictures to draw, so that
// hundreds of cubes can be scanned.
SideScan scan_of(const Measured& measured) {
    SideScan scan(2);
    for (const std::vector<cv::Vec3f>& lab : measured) {
        SideRead read;
        read.size = 2;
        read.centres = {{300.0F, 160.0F}, {340.0F, 160.0F}, {300.0F, 200.0F}, {340.0F, 200.0F}};
        read.lab = lab;
        read.pitch = 40.0F;
        read.stickers_found = 4;
        read.found.assign(4, true);
        // The first frame only says where the side is; eight more count it.
        for (int frame = 0; frame < 10; ++frame) {
            scan.add(read, 33.0F);
        }
        scan.add(std::nullopt);
    }
    return scan;
}

// Whether every one of `cubes` is the first of them, held some way up.
bool all_one_cube(const std::vector<NCube>& cubes) {
    return !cubes.empty() && std::ranges::all_of(cubes, [&](const NCube& each) {
        return is_cube(each, cubes.front());
    });
}

// How many arrangements of the sides the scan's names make, mirror images and turned
// copies and all: more than one is what used to leave a 2x2 asking for more.
std::size_t arrangements_of(const SideScan& scan) {
    const cube::vision::ScanDiagnosis diagnosis = scan.diagnose();
    return cube::test::must_have(diagnosis.assembly).candidates;
}

// A name the naming gave a sticker, as the colour it names.
Color colour_named(cube::model::FacetColor name) {
    using cube::model::FacetColor;
    switch (name) {
        case FacetColor::white:
            return Color::White;
        case FacetColor::yellow:
            return Color::Yellow;
        case FacetColor::green:
            return Color::Green;
        case FacetColor::blue:
            return Color::Blue;
        case FacetColor::orange:
            return Color::Orange;
        case FacetColor::red:
        case FacetColor::unknown:
            break;
    }
    return Color::Red;
}

// What the list would be if every mirror image were left out, sure of the names or not:
// the arrangements of the sides, as named, that a person could be holding.
std::vector<NCube> without_mirror_images(const SideScan& scan) {
    const cube::vision::ScanDiagnosis diagnosis = scan.diagnose();
    const auto& naming = cube::test::must_have(diagnosis.naming);
    cube::nxn::ScannedSides sides;
    for (std::size_t side = 0; side < sides.size(); ++side) {
        for (const cube::model::Facelet& facelet : naming.faces.at(side)) {
            sides.at(side).push_back(colour_named(facelet.color));
        }
    }
    std::vector<NCube> cubes = cube::nxn::assemble_all_scanned_sides(2, sides, 257);
    std::erase_if(cubes, [](const NCube& each) {
        return std::ranges::none_of(cube::nxn::standard_renamings(each), [](const auto& to) {
            return std::ranges::all_of(kColours, [&to](Color colour) {
                return to.at(static_cast<std::size_t>(colour)) == colour;
            });
        });
    });
    return cubes;
}

NCube red_and_orange_traded(const NCube& cube) {
    const std::array<Color, 6> to = red_and_orange_exchanged();
    std::vector<Color> stickers(cube.facelets().begin(), cube.facelets().end());
    for (Color& sticker : stickers) {
        sticker = to.at(static_cast<std::size_t>(sticker));
    }
    return NCube::from_facelets(cube.size(), stickers).value();
}

NCube scrambled_2x2(unsigned seed) {
    // Every third one only a few turns from solved, where sides look alike and the
    // sides fit the most ways.
    return cube::nxn::random_scramble(
        {.size = 2, .seed = seed, .moves = seed % 3 == 0 ? 1 + static_cast<int>(seed % 5) : 30});
}

}  // namespace

TEST_CASE("a 2x2 whose sides fit only one real cube is read, and read right",
          "[vision][nxn][mirrors]") {
    std::size_t scanned = 0;
    std::size_t settled = 0;
    for (const Drawing& drawing : {
             even_light(),
             cube::test::warm_lamp_drawing(),
             evening_lamp_drawing({1.0F, 1.0F, 1.0F}),
         }) {
        for (unsigned seed = 1; seed <= 60; ++seed) {
            CAPTURE(seed);
            const NCube cube = scrambled_2x2(seed);
            const SideScan scan = scan_of(measured_in(sides_held_up(cube, seed), drawing));
            if (scan.sides().size() < 6) {
                continue;  // two sides that look alike are taken for one
            }
            ++scanned;
            const auto made = scan.scanned_n();
            if (made.has_value()) {
                CHECK(is_cube(made->cube, cube));
                settled += arrangements_of(scan) > 1 ? 1U : 0U;
            } else {
                // Still asking only where the sides really do fit two different cubes.
                CHECK(made.error() == cube::CubeError::ambiguous_scan);
                CHECK_FALSE(all_one_cube(scan.candidates()));
            }
        }
    }
    // Cubes that were left asking for more when mirror images counted.
    WARN("settled " << settled << " of " << scanned);
    CHECK(settled > scanned / 10);
}

TEST_CASE("a lamp that trades red and orange does not make a 2x2's mirror image its cube",
          "[vision][nxn][mirrors]") {
    // With less green in the evening lamp, the naming now and then calls the orange red
    // and the red orange. Under those names the cube in the hand is a mirror image, and
    // where its sides also make a real cube, that one is not it. Leaving the mirror images
    // out regardless would answer with it; the scan has to go on asking.
    const Drawing lamp = evening_lamp_drawing({1.0F, 0.65F, 1.0F});
    std::size_t would_have_been_wrong = 0;
    for (unsigned seed = 1; seed <= 300; ++seed) {
        CAPTURE(seed);
        const NCube cube = scrambled_2x2(seed);
        const SideScan scan = scan_of(measured_in(sides_held_up(cube, seed), lamp));
        const auto made = scan.scanned_n();
        if (made.has_value()) {
            CHECK(is_cube(made->cube, cube));
            continue;
        }
        // The cube in the hand is never missing from those listed, its red and orange
        // perhaps the other way round.
        const std::vector<NCube> listed = scan.candidates();
        if (!listed.empty()) {
            CHECK(std::ranges::any_of(listed, [&](const NCube& each) {
                return is_cube(each, cube) || is_cube(red_and_orange_traded(each), cube);
            }));
        }
        if (scan.sides().size() < 6) {
            continue;
        }
        const std::vector<NCube> real = without_mirror_images(scan);
        if (all_one_cube(real) && !is_cube(real.front(), cube)) {
            ++would_have_been_wrong;
            CHECK(made.error() == cube::CubeError::ambiguous_scan);
            // So the list keeps the mirror images, which say that it cannot be sure.
            CHECK(listed.size() > real.size());
        }
    }
    // The case means what it says only if the lamp did set that trap.
    WARN("traps " << would_have_been_wrong);
    CHECK(would_have_been_wrong > 0);
}

TEST_CASE("a 2x2 with a sticker that could be either of two colours goes on asking",
          "[vision][nxn][mirrors]") {
    // A cube read in even light that only leaving its mirror images out settles...
    const Drawing light = even_light();
    std::optional<unsigned> found;
    for (unsigned seed = 1; seed <= 60 && !found.has_value(); ++seed) {
        const SideScan scan = scan_of(measured_in(sides_held_up(scrambled_2x2(seed), seed), light));
        if (scan.sides().size() == 6 && scan.scanned_n().has_value() && arrangements_of(scan) > 1) {
            found = seed;
        }
    }
    const unsigned seed = cube::test::must_have(found);

    // ...and the same with one red sticker part of the way to orange. It is still called
    // red, but it might not be, and then neither might a mirror image be one.
    const HeldUp held = sides_held_up(scrambled_2x2(seed), seed);
    Measured measured = measured_in(held, light);
    const cv::Vec3f red = lab_of(light.paint(Color::Red));
    const cv::Vec3f orange = lab_of(light.paint(Color::Orange));
    bool moved = false;
    for (std::size_t side = 0; side < held.size() && !moved; ++side) {
        for (std::size_t cell = 0; cell < held.at(side).size() && !moved; ++cell) {
            if (held.at(side).at(cell) == Color::Red) {
                measured.at(side).at(cell) = (red * 0.6F) + (orange * 0.4F);
                moved = true;
            }
        }
    }
    REQUIRE(moved);
    const SideScan scan = scan_of(measured);
    const auto made = scan.scanned_n();
    REQUIRE_FALSE(made.has_value());
    CHECK(made.error() == cube::CubeError::ambiguous_scan);
}

TEST_CASE("a scrambled 2x2 that six sides leave open is among the cubes listed",
          "[vision][nxn][candidates]") {
    std::size_t open = 0;
    for (unsigned seed = 1; seed <= 40 && open < 3; ++seed) {
        CAPTURE(seed);
        const NCube cube = cube::nxn::random_scramble({.size = 2, .seed = seed, .moves = 30});
        SideScan scan(2);
        show_cube(scan, cube, seed, even_light(), 0.6F);
        const auto made = scan.scanned_n();
        if (made.has_value() || made.error() != cube::CubeError::ambiguous_scan) {
            continue;
        }
        ++open;
        const std::vector<NCube> cubes = scan.candidates();
        CHECK(
            std::ranges::any_of(cubes, [&](const NCube& listed) { return is_cube(listed, cube); }));
    }
    // One 2x2 in sixteen or so is left open by six flat sides, in a light that lets the
    // scan leave out the mirror images.
    CHECK(open > 0);
}

TEST_CASE("a scan that has its cube lists that one", "[vision][nxn][candidates]") {
    for (const int size : {3, 5}) {
        CAPTURE(size);
        const NCube cube = cube::nxn::random_scramble({.size = size, .seed = 31, .moves = 100});
        SideScan scan(size);
        show_cube(scan, cube, 9U, even_light(), 0.65F);
        const auto made = scan.scanned_n();
        REQUIRE(made.has_value());
        const std::vector<NCube> cubes = scan.candidates();
        REQUIRE(cubes.size() == 1);
        CHECK(cubes.front() == made->cube);
    }
}
