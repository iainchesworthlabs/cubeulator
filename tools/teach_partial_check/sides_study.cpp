// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// For every lesson, every set of sides and a great many learners' cubes:
//   - a finished cube: do those sides PROVE it finished (no cube a person could
//     hold shows the same there and is not)?
//   - an unfinished one: could it still pass for finished (the false "Done" of
//     a check that takes what it has not seen on trust)? If not, do the sides
//     say whether it is "nearly" or "something earlier broke"?
#include "learner_cubes.hpp"
#include "pieces.hpp"
#include "studies.hpp"

#include <cube/nxn/outside_view.hpp>
#include <cube/nxn/scan_assembly.hpp>
#include <cube/solver/outside_view.hpp>
#include <cube/solver/scan_assembly.hpp>
#include <cube/teach/teach.hpp>
#include <cube/vision/color_classification.hpp>
#include <cube/vision/corner_view.hpp>
#include <cube/vision/direct_scan.hpp>

#include <fmt/format.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace partial_check {

namespace {

using cube::teach::Report;

constexpr std::array kLessons = {
    LessonId::Daisy,         LessonId::WhiteCross,    LessonId::WhiteCorners,
    LessonId::MiddleLayer,   LessonId::YellowCross,   LessonId::MatchEdges,
    LessonId::PlaceCorners3, LessonId::TwistCorners3, LessonId::WhiteSide2,
    LessonId::PlaceCorners2, LessonId::TwistCorners2,
};

[[nodiscard]] std::string_view title(LessonId lesson) {
    switch (lesson) {
        case LessonId::Meet3:
            return "3x3 meet";
        case LessonId::Daisy:
            return "3x3 daisy";
        case LessonId::WhiteCross:
            return "3x3 white cross";
        case LessonId::WhiteCorners:
            return "3x3 white corners";
        case LessonId::MiddleLayer:
            return "3x3 middle layer";
        case LessonId::YellowCross:
            return "3x3 yellow cross";
        case LessonId::MatchEdges:
            return "3x3 match the edges";
        case LessonId::PlaceCorners3:
            return "3x3 place the corners";
        case LessonId::TwistCorners3:
            return "3x3 twist the corners";
        case LessonId::Meet2:
            return "2x2 meet";
        case LessonId::WhiteSide2:
            return "2x2 white side";
        case LessonId::PlaceCorners2:
            return "2x2 place the corners";
        case LessonId::TwistCorners2:
            return "2x2 twist the corners";
    }
    return "?";
}

// The sides where a lesson's own new work shows: what a check that looked no
// further would ask for.
[[nodiscard]] SideSet where_it_shows(LessonId lesson) {
    const SideSet round =
        side_bit(Face::F) | side_bit(Face::R) | side_bit(Face::B) | side_bit(Face::L);
    switch (lesson) {
        case LessonId::WhiteCross:
        case LessonId::WhiteCorners:
        case LessonId::WhiteSide2:
            return side_bit(Face::D);
        case LessonId::MiddleLayer:
        case LessonId::MatchEdges:
        case LessonId::PlaceCorners3:
        case LessonId::PlaceCorners2:
            return round;
        case LessonId::Meet3:
        case LessonId::Meet2:
        case LessonId::Daisy:
        case LessonId::YellowCross:
        case LessonId::TwistCorners3:
        case LessonId::TwistCorners2:
            break;
    }
    return side_bit(Face::U);
}

[[nodiscard]] std::string letters(SideSet sides) {
    std::string out;
    for (const Face face : {Face::U, Face::D, Face::F, Face::R, Face::B, Face::L}) {
        if ((sides & side_bit(face)) != 0) {
            out += "UDLRFB"[static_cast<std::size_t>(face)];
        }
    }
    return out;
}

[[nodiscard]] int count_of(SideSet sides) {
    return std::popcount(static_cast<unsigned>(sides));
}

// One cube. Bit s of a mask is about seeing the set of sides s.
struct Record {
    Mistake mistake{};
    // Finished: the sides prove it. Not finished: they leave it possible.
    std::uint64_t yes = 0;
    // Not finished only: the sides say "nearly" or "something earlier broke".
    std::uint64_t told = 0;
    // Not finished, a sample only: the sides settle the whole report, the
    // pieces left and the stickers to light included.
    std::uint64_t settled = 0;
    bool earlier_broken = false;
};

struct Lesson {
    LessonId id{};
    Condition made;
    Condition before;
    std::vector<Record> finished{};
    std::vector<Record> unfinished{};
    std::size_t sampled = 0;
};

// How many learners of each lesson also have the whole report asked for, which
// is far the dearest question.
constexpr std::uint32_t kReportSample = 150;
// A set of sides that leaves more cubes than this possible settles nothing.
constexpr int kMostCubes = 4000;

[[nodiscard]] bool same_report(const Report& a, const Report& b) {
    auto left = a.facelets;
    auto right = b.facelets;
    std::ranges::sort(left);
    std::ranges::sort(right);
    return a.verdict == b.verdict && a.first_undone == b.first_undone &&
           a.pieces_left == b.pieces_left && a.misplaced == b.misplaced && left == right;
}

// Whether the engine says the same of every cube within `places`: the whole
// report, or only the verdict.
[[nodiscard]] bool engine_agrees(const Model& model, const Places& places, LessonId lesson,
                                 const Report& truth, bool whole_report) {
    int left = kMostCubes;
    return model.each_cube(places, [&](const Pieces& pieces) {
        const auto report = cube::teach::check(model.cube_of(pieces), lesson);
        return --left > 0 && report &&
               (whole_report ? same_report(*report, truth) : report->verdict == truth.verdict);
    });
}

[[nodiscard]] bool is_twist(LessonId lesson) {
    return lesson == LessonId::TwistCorners3 || lesson == LessonId::TwistCorners2;
}

[[nodiscard]] Record examine(const Model& model, const Lesson& lesson, const LearnerCube& learner,
                             const Report& truth, bool sample) {
    Record record{.mistake = learner.mistake,
                  .earlier_broken = truth.verdict == Report::Verdict::EarlierBroken};
    for (int sides = 1; sides < kSideSets; ++sides) {
        const Places places = model.seen(learner.cube, static_cast<SideSet>(sides));
        const std::uint64_t bit = std::uint64_t{1} << static_cast<unsigned>(sides);
        const bool many = count_of(static_cast<SideSet>(sides)) >= 4;
        if (truth.verdict == Report::Verdict::Done) {
            if (!model.can_fail(places, lesson.made)) {
                record.yes |= bit;
            }
            continue;
        }
        if (model.can_meet(places, lesson.made)) {
            record.yes |= bit;
            continue;
        }
        // Part way through the Twist a cube that looks broken is "nearly", which
        // only the engine can say, a cube at a time.
        const bool told =
            is_twist(lesson.id)
                ? many && engine_agrees(model, places, lesson.id, truth, false)
                : model.can_meet(places, lesson.before) != model.can_fail(places, lesson.before);
        if (told) {
            record.told |= bit;
            if (sample && many && engine_agrees(model, places, lesson.id, truth, true)) {
                record.settled |= bit;
            }
        }
    }
    return record;
}

// --- Summing up --------------------------------------------------------------

using Order = std::array<Face, 6>;

// The sides asked for, one at a time, in `order`: how many until `mask` has the
// set seen so far, or 7 if it never does.
[[nodiscard]] int asked(const Order& order, std::uint64_t mask) {
    unsigned seen = 0U;
    for (int i = 0; i < 6; ++i) {
        seen |= side_bit(order.at(static_cast<std::size_t>(i)));
        if (((mask >> seen) & 1U) != 0U) {
            return i + 1;
        }
    }
    return 7;
}

[[nodiscard]] Order best_order(const std::vector<Record>& finished) {
    Order order{Face::U, Face::D, Face::L, Face::R, Face::F, Face::B};
    Order best = order;
    std::uint64_t fewest = ~std::uint64_t{0};
    do {
        std::uint64_t total = 0;
        for (const Record& record : finished) {
            total += static_cast<std::uint64_t>(asked(order, record.yes));
        }
        if (total < fewest) {
            fewest = total;
            best = order;
        }
    } while (std::ranges::next_permutation(order).found);
    return best;
}

[[nodiscard]] double percent(std::size_t part, std::size_t whole) {
    return whole == 0 ? 0.0 : 100.0 * static_cast<double>(part) / static_cast<double>(whole);
}

[[nodiscard]] std::size_t with(const std::vector<Record>& records, SideSet sides) {
    return static_cast<std::size_t>(std::ranges::count_if(
        records, [sides](const Record& r) { return ((r.yes >> sides) & 1U) != 0U; }));
}

struct Summary {
    LessonId lesson{};
    Order order{};
    // The fewest sides that, asked in order, prove every finished cube in a
    // hundred, bar one.
    int needed = 6;
    double mean_finished = 0.0;
};

Summary report(const Lesson& lesson) {
    const std::size_t finished = lesson.finished.size();
    const std::size_t unfinished = lesson.unfinished.size();
    const auto broken =
        static_cast<std::size_t>(std::ranges::count_if(lesson.unfinished, &Record::earlier_broken));
    fmt::print("\n=== {}: {} finished cubes, {} not ({} of those with something earlier broken)\n",
               title(lesson.id), finished, unfinished, broken);

    fmt::print("  sides | proves Done best   of finished | false Done least by   of unfinished\n");
    for (int count = 1; count <= 6; ++count) {
        SideSet prover = 0;
        SideSet sharpest = 0;
        std::size_t proved = 0;
        std::size_t fooled = unfinished + 1;
        for (int sides = 1; sides < kSideSets; ++sides) {
            const auto set = static_cast<SideSet>(sides);
            if (count_of(set) != count) {
                continue;
            }
            if (const std::size_t n = with(lesson.finished, set); prover == 0 || n > proved) {
                prover = set;
                proved = n;
            }
            if (const std::size_t n = with(lesson.unfinished, set); n < fooled) {
                sharpest = set;
                fooled = n;
            }
        }
        fmt::print("    {}   | {:<6}                {:6.2f}% | {:<6}                  {:6.2f}%\n",
                   count, letters(prover), percent(proved, finished), letters(sharpest),
                   percent(fooled, unfinished));
    }

    Summary summary{.lesson = lesson.id, .order = best_order(lesson.finished)};
    std::array<std::size_t, 8> after{};
    std::size_t total = 0;
    for (const Record& record : lesson.finished) {
        const int n = asked(summary.order, record.yes);
        ++after.at(static_cast<std::size_t>(n));
        total += static_cast<std::size_t>(n);
    }
    summary.mean_finished = static_cast<double>(total) / static_cast<double>(finished);
    std::string order;
    for (const Face face : summary.order) {
        order += "UDLRFB"[static_cast<std::size_t>(face)];
    }
    fmt::print("  best order to ask in: {}. Finished cubes proved after (cumulative):", order);
    std::size_t so_far = 0;
    summary.needed = 0;
    for (int n = 1; n <= 6; ++n) {
        so_far += after.at(static_cast<std::size_t>(n));
        fmt::print("  {}:{:.1f}%", n, percent(so_far, finished));
        if (summary.needed == 0 && percent(so_far, finished) >= 99.0) {
            summary.needed = n;
        }
    }
    fmt::print("\n  mean sides for a finished cube: {:.2f}", summary.mean_finished);

    // With hindsight: the smallest set that would have proved each one.
    std::size_t least = 0;
    for (const Record& record : lesson.finished) {
        int smallest = 6;
        for (int sides = 1; sides < kSideSets; ++sides) {
            if (((record.yes >> static_cast<unsigned>(sides)) & 1U) != 0U) {
                smallest = std::min(smallest, count_of(static_cast<SideSet>(sides)));
            }
        }
        least += static_cast<std::size_t>(smallest);
    }
    fmt::print(" (choosing sides with hindsight: {:.2f})\n",
               static_cast<double>(least) / static_cast<double>(finished));

    // An unfinished cube, asked in the same order.
    double no = 0.0;
    double verdict = 0.0;
    double whole = 0.0;
    for (const Record& record : lesson.unfinished) {
        // Ruled out: the first set that no longer leaves "Done" possible.
        no += std::min(asked(summary.order, ~record.yes), 6);
        verdict += std::min(asked(summary.order, record.told), 6);
    }
    for (std::size_t i = 0; i < lesson.sampled; ++i) {
        whole += std::min(asked(summary.order, lesson.unfinished.at(i).settled), 6);
    }
    fmt::print(
        "  an unfinished cube, same order, mean sides: ruled out {:.2f}; nearly or broken "
        "{:.2f}; which pieces to light (of {}) {:.2f}\n",
        no / static_cast<double>(unfinished), verdict / static_cast<double>(unfinished),
        lesson.sampled, lesson.sampled == 0 ? 0.0 : whole / static_cast<double>(lesson.sampled));

    // Checks that stop short of proof. (Not for the daisy: its own sides are
    // the top one, and taking the rest on trust accepts any cube, a daisy part
    // dropped being a daisy too.)
    if (lesson.id != LessonId::Daisy) {
        const SideSet shows = where_it_shows(lesson.id);
        fmt::print("  false Done, looking only where the lesson's work shows ({}): {:.2f}%\n",
                   letters(shows), percent(with(lesson.unfinished, shows), unfinished));
    }
    unsigned seen = 0U;
    std::array<SideSet, 3> short_of{};
    for (int i = 0; i < 6; ++i) {
        seen |= side_bit(summary.order.at(static_cast<std::size_t>(i)));
        if (i >= 2 && i <= 4) {
            short_of.at(static_cast<std::size_t>(i - 2)) = static_cast<SideSet>(seen);
        }
    }
    for (const SideSet set : short_of) {
        fmt::print("  false Done, first {} of that order and the rest on trust: {:.2f}%",
                   count_of(set), percent(with(lesson.unfinished, set), unfinished));
        // The mistake it misses most often.
        double worst = 0.0;
        Mistake which{};
        for (std::size_t m = 0; m < kMistakes; ++m) {
            std::size_t of_kind = 0;
            std::size_t missed = 0;
            for (const Record& record : lesson.unfinished) {
                if (static_cast<std::size_t>(record.mistake) == m) {
                    ++of_kind;
                    missed += static_cast<std::size_t>((record.yes >> set) & 1U);
                }
            }
            if (of_kind > 0 && percent(missed, of_kind) > worst) {
                worst = percent(missed, of_kind);
                which = static_cast<Mistake>(m);
            }
        }
        if (worst > 0.0) {
            fmt::print("  (worst: {}, {:.1f}%)", name_of(which), worst);
        }
        fmt::print("\n");
    }
    return summary;
}

// --- When the app cannot be sure which way up a side was shown ---------------

constexpr std::uint32_t kRollSample = 150;

// A check that asks for `sides` and says Done only when they prove it.
[[nodiscard]] bool says_done(const Model& model, const Lesson& lesson, const Places& places) {
    return model.can_meet(places, lesson.made) && !model.can_fail(places, lesson.made);
}

// The cube as the app would believe it if, asked for side `asked`, the learner
// showed `shown` instead.
[[nodiscard]] NCube shown_instead(const NCube& cube, Face asked, Face shown) {
    const std::size_t area = cube.geometry().face_area();
    std::vector<Color> stickers(cube.facelets().begin(), cube.facelets().end());
    for (std::size_t i = 0; i < area; ++i) {
        std::swap(stickers.at((static_cast<std::size_t>(asked) * area) + i),
                  stickers.at((static_cast<std::size_t>(shown) * area) + i));
    }
    return NCube::from_facelets(cube.size(), stickers).value();
}

// A 2x2 has no centres to say which side is in front of the camera.
void report_wrong_side(const Model& model, const Lesson& lesson, const Summary& summary) {
    unsigned set = 0U;
    for (int i = 0; i < summary.needed; ++i) {
        set |= side_bit(summary.order.at(static_cast<std::size_t>(i)));
    }
    const auto sides = static_cast<SideSet>(set);
    std::size_t finished = 0;
    std::size_t still_done = 0;
    std::size_t unfinished = 0;
    std::size_t fooled = 0;
    for (std::uint32_t seed = 0; seed < kRollSample; ++seed) {
        for (const LearnerCube& learner : learner_cubes(lesson.id, seed)) {
            const auto truth = cube::teach::check(learner.cube, lesson.id).value();
            const Face asked = summary.order.at(seed % static_cast<std::uint32_t>(summary.needed));
            const auto shown = static_cast<Face>(
                (static_cast<std::uint32_t>(asked) + 1U + ((seed / 6U) % 5U)) % 6U);
            const bool says = says_done(
                model, lesson, model.seen(shown_instead(learner.cube, asked, shown), sides));
            if (truth.verdict == Report::Verdict::Done) {
                ++finished;
                still_done += says ? 1U : 0U;
            } else {
                ++unfinished;
                fooled += says ? 1U : 0U;
            }
        }
    }
    fmt::print(
        "  {:<22} one side asked for and another shown: Done still {:5.1f}%, false Done "
        "{:5.2f}% of {}\n",
        title(lesson.id), percent(still_done, finished), percent(fooled, unfinished), unfinished);
}

void report_rolls(const Model& model, const Lesson& lesson, const Summary& summary) {
    unsigned set = 0U;
    for (int i = 0; i < summary.needed; ++i) {
        set |= side_bit(summary.order.at(static_cast<std::size_t>(i)));
    }
    const auto sides = static_cast<SideSet>(set);
    std::size_t finished = 0;
    std::size_t upright = 0;
    std::size_t any_way_up = 0;
    std::size_t turned_finished = 0;
    std::size_t turned_accepted = 0;
    std::size_t unfinished = 0;
    std::size_t turned_fooled = 0;
    for (std::uint32_t seed = 0; seed < kRollSample; ++seed) {
        for (const LearnerCube& learner : learner_cubes(lesson.id, seed)) {
            const auto truth = cube::teach::check(learner.cube, lesson.id).value();
            const bool done = truth.verdict == Report::Verdict::Done;
            // One of the sides shown a quarter, half or three-quarter turn round.
            Rolls one{};
            std::uint32_t pick = (seed * 7U) % static_cast<std::uint32_t>(summary.needed);
            const auto wrong =
                static_cast<std::size_t>(summary.order.at(static_cast<std::size_t>(pick)));
            one.at(wrong) = 1 + static_cast<int>((seed / 6U) % 3U);
            const bool fooled = says_done(model, lesson, model.seen(learner.cube, sides, one));
            if (!done) {
                ++unfinished;
                turned_fooled += fooled ? 1U : 0U;
                continue;
            }
            ++finished;
            ++turned_finished;
            turned_accepted += fooled ? 1U : 0U;
            if (!says_done(model, lesson, model.seen(learner.cube, sides))) {
                continue;
            }
            ++upright;
            // Proved without knowing which way up any side was: every way of
            // turning them has to leave no unfinished cube possible.
            bool proved = true;
            const int ways = 1 << (2 * summary.needed);
            for (int way = 1; way < ways && proved; ++way) {
                Rolls rolls{};
                for (int i = 0; i < summary.needed; ++i) {
                    rolls.at(static_cast<std::size_t>(
                        summary.order.at(static_cast<std::size_t>(i)))) = (way >> (2 * i)) & 3;
                }
                proved = !model.can_fail(model.seen(learner.cube, sides, rolls), lesson.made);
            }
            any_way_up += proved ? 1U : 0U;
        }
    }
    fmt::print(
        "  {:<22} {} sides ({:<5}) | proved upright {:5.1f}% | proved not knowing which way "
        "up {:5.1f}% | one side turned: Done still {:5.1f}%, false Done {:5.2f}% of {}\n",
        title(lesson.id), summary.needed, letters(sides), percent(upright, finished),
        percent(any_way_up, finished), percent(turned_accepted, turned_finished),
        percent(turned_fooled, unfinished), unfinished);
}

// --- The full scan, for comparison -------------------------------------------

constexpr std::uint32_t kScanSample = 60;
// Frames a side is held for: one to be still against, and those that count.
constexpr std::size_t kFramesHeld = cube::vision::SideScan::kMinReads + 1;

[[nodiscard]] cube::model::FacetColor name_of_colour(Color colour) {
    using cube::model::FacetColor;
    constexpr std::array kNames = {FacetColor::white, FacetColor::yellow, FacetColor::green,
                                   FacetColor::blue,  FacetColor::orange, FacetColor::red};
    return kNames.at(static_cast<std::size_t>(colour));
}

[[nodiscard]] cv::Vec3f palette_lab(Color colour) {
    static const cube::vision::ColorPalette palette = cube::vision::default_palette();
    const auto entry = std::ranges::find(palette.entries, name_of_colour(colour),
                                         &cube::vision::PaletteEntry::color);
    return entry->lab;
}

// A side of `cube` as the scan reads it when it makes no mistake.
template <typename Side>
void fill_side(Side& side, const NCube& cube, Face face, float left) {
    const auto n = static_cast<std::size_t>(cube.size());
    const std::vector<Color> view = cube::nxn::outside_view(cube, face);
    side.pitch = 40.0F;
    side.found.assign(n * n, true);
    side.centres.clear();
    side.lab.clear();
    for (std::size_t i = 0; i < n * n; ++i) {
        side.centres.emplace_back(left + (40.0F * static_cast<float>(i % n)),
                                  100.0F + (40.0F * static_cast<float>(i / n)));
        side.lab.push_back(palette_lab(view.at(i)));
    }
}

// The app's own scan, shown the six sides of `cube` one at a time, square and
// still.
[[nodiscard]] cube::vision::SideScan six_sides_of(const NCube& cube) {
    cube::vision::SideScan scan(cube.size());
    for (const Face face : cube::solver::kAllFaces) {
        cube::vision::SideRead read;
        read.size = cube.size();
        read.stickers_found = cube.size() * cube.size();
        fill_side(read, cube, face, 100.0F);
        for (std::size_t frame = 0; frame < kFramesHeld; ++frame) {
            scan.add(read);
        }
        scan.add(std::nullopt);
    }
    return scan;
}

// Every cube the six sides make that a real cube could be, put together as the
// app puts them together, mirror images left out.
[[nodiscard]] std::vector<NCube> cubes_from_six_sides(const NCube& cube) {
    if (cube.size() == 2) {
        cube::nxn::ScannedSides sides;
        for (const Face face : cube::solver::kAllFaces) {
            sides.at(static_cast<std::size_t>(face)) = cube::nxn::outside_view(cube, face);
        }
        std::vector<NCube> cubes = cube::nxn::assemble_all_scanned_sides(2, sides, 512);
        std::erase_if(cubes, [](const NCube& one) {
            return std::ranges::none_of(cube::nxn::standard_renamings(one), [](const auto& to) {
                for (std::size_t i = 0; i < to.size(); ++i) {
                    if (static_cast<std::size_t>(to.at(i)) != i) {
                        return false;
                    }
                }
                return true;
            });
        });
        return cubes;
    }
    std::array<std::array<cube::model::Facelet, 9>, 6> faces{};
    for (const Face face : cube::solver::kAllFaces) {
        const std::vector<Color> view = cube::nxn::outside_view(cube, face);
        for (std::size_t i = 0; i < view.size(); ++i) {
            faces.at(static_cast<std::size_t>(face)).at(i) = {name_of_colour(view.at(i)), 1.0F};
        }
    }
    std::vector<NCube> cubes;
    for (const cube::solver::Cube& one : cube::solver::assemble_all_scanned_faces(faces, 64)) {
        cubes.push_back(NCube::from_cube3(one));
    }
    return cubes;
}

[[nodiscard]] bool same_but_turned(const NCube& a, const NCube& b) {
    for (std::size_t rotation = 0; rotation < 24; ++rotation) {
        NCube turned = a;
        turned.apply(a.geometry().rotation_permutation(rotation));
        if (turned == b) {
            return true;
        }
    }
    return false;
}

// Which edge of the view of `face` runs against `other`.
[[nodiscard]] cube::vision::GridEdge edge_against(Face face, Face other) {
    using cube::vision::GridEdge;
    if (cube::solver::top_of(face) == other) {
        return GridEdge::Top;
    }
    if (cube::solver::right_of(face) == other) {
        return GridEdge::Right;
    }
    if (cube::solver::opposite(cube::solver::top_of(face)) == other) {
        return GridEdge::Bottom;
    }
    return GridEdge::Left;
}

// Shows the scan every pair of neighbouring sides at once, each three times.
void show_every_edge(cube::vision::SideScan& scan, const NCube& cube) {
    for (int again = 0; again < 3; ++again) {
        for (const Face first : cube::solver::kAllFaces) {
            for (const Face second : cube::solver::kAllFaces) {
                if (second <= first || second == cube::solver::opposite(first)) {
                    continue;
                }
                cube::vision::CornerRead read;
                read.size = cube.size();
                read.sides.resize(2);
                fill_side(read.sides.at(0), cube, first, 100.0F);
                fill_side(read.sides.at(1), cube, second, 300.0F);
                read.edges.push_back({.first = 0,
                                      .second = 1,
                                      .on_first = edge_against(first, second),
                                      .on_second = edge_against(second, first)});
                scan.add_corner(read);
                scan.add_corner(read);
            }
        }
    }
}

void report_after_corners(std::string_view what, const NCube& cube) {
    cube::vision::SideScan scan = six_sides_of(cube);
    const auto before = scan.scanned_n();
    show_every_edge(scan, cube);
    const auto diagnosis = scan.diagnose();
    std::size_t most = 0;
    std::size_t leaders = 0;
    if (diagnosis.assembly) {
        for (const std::size_t fits : diagnosis.assembly->corner_fits) {
            leaders = fits > most ? 1 : leaders + (fits == most ? 1U : 0U);
            most = std::max(most, fits);
        }
    }
    fmt::print(
        "  {}: from six sides: {}; then every pair of neighbouring sides at once "
        "({} views kept): {}",
        what, before ? "read" : cube::to_string(before.error()), scan.corner_reads(),
        diagnosis.result_n ? "read" : cube::to_string(diagnosis.result_n.error()));
    if (!diagnosis.result_n) {
        fmt::print(" ({} cubes tie, each fitting {} views)", leaders, most);
    }
    fmt::print("\n");
}

// Whether being shown more can ever settle a solved 2x2, with a scrambled one
// that six sides leave open as the control.
void report_solved_2x2() {
    report_after_corners("a solved 2x2", NCube::solved(2).value());
    for (std::uint32_t seed = 1; seed < 500; ++seed) {
        const NCube cube = cube::nxn::random_scramble({.size = 2, .seed = seed, .moves = 30});
        const auto scanned = six_sides_of(cube).scanned_n();
        const std::vector<NCube> cubes = cubes_from_six_sides(cube);
        if (!scanned && scanned.error() == cube::CubeError::ambiguous_scan && cubes.size() > 1 &&
            !same_but_turned(cubes.at(0), cubes.at(1))) {
            report_after_corners("control, a scrambled 2x2", cube);
            break;
        }
    }
}

struct Scans {
    std::size_t all = 0;
    std::size_t done = 0;   // one cube, and the right verdict on it
    std::size_t asks = 0;   // several cubes fit: it asks to be shown a corner
    std::size_t stuck = 0;  // never has six sides: two taken for one
    std::size_t wrong = 0;  // a cube with another verdict, or none at all
    // Of those it asks about: every cube that fits has the same verdict, so a
    // check could answer without asking.
    std::size_t agree = 0;
    // Of those it asks about: two of the cubes that fit are one cube turned
    // round, which no view can tell apart.
    std::size_t copies = 0;

    void print(std::string_view who) const {
        fmt::print(
            "    {:<9} {:5} cubes: answers from six flat sides {:5.1f}%, asks for a corner "
            "too {:5.1f}%, never gets six sides {:5.1f}%, wrong {:4.1f}%\n",
            who, all, percent(done, all), percent(asks, all), percent(stuck, all),
            percent(wrong, all));
        if (asks > 0) {
            fmt::print(
                "              of those asking: all the cubes that fit give one verdict "
                "{:5.1f}%; some are one cube turned round {:5.1f}%\n",
                percent(agree, asks), percent(copies, asks));
        }
    }
};

void report_full_scan(LessonId lesson) {
    Scans finished;
    Scans every;
    for (std::uint32_t seed = 0; seed < kScanSample; ++seed) {
        for (const LearnerCube& learner : learner_cubes(lesson, seed)) {
            const auto truth = cube::teach::check(learner.cube, lesson).value();
            const auto scanned = six_sides_of(learner.cube).scanned_n();
            std::size_t Scans::* outcome = &Scans::wrong;
            bool agree = false;
            bool copies = false;
            if (scanned) {
                const auto report = cube::teach::check(scanned->cube, lesson);
                if (report && report->verdict == truth.verdict) {
                    outcome = &Scans::done;
                }
            } else if (scanned.error() == cube::CubeError::ambiguous_scan) {
                outcome = &Scans::asks;
                const std::vector<NCube> cubes = cubes_from_six_sides(learner.cube);
                agree = std::ranges::all_of(cubes, [&](const NCube& one) {
                    const auto report = cube::teach::check(one, lesson);
                    return report && report->verdict == truth.verdict;
                });
                for (std::size_t i = 0; i < cubes.size() && !copies; ++i) {
                    for (std::size_t j = i + 1; j < cubes.size() && !copies; ++j) {
                        copies = same_but_turned(cubes.at(i), cubes.at(j));
                    }
                }
            } else if (scanned.error() == cube::CubeError::face_capture_incomplete) {
                outcome = &Scans::stuck;
            }
            const auto count = [&](Scans& scans) {
                ++scans.all;
                ++(scans.*outcome);
                scans.agree += agree ? 1U : 0U;
                scans.copies += copies ? 1U : 0U;
            };
            count(every);
            if (truth.verdict == Report::Verdict::Done) {
                count(finished);
            }
        }
    }
    fmt::print("  {}\n", title(lesson));
    finished.print("finished");
    every.print("all");
}

}  // namespace

int run_sides(std::uint32_t learners, unsigned threads) {
    const Model two(2);
    const Model three(3);
    const auto model_of = [&](LessonId lesson) -> const Model& {
        return cube::teach::cube_size(cube::teach::course_of(lesson)) == 2 ? two : three;
    };

    std::vector<Lesson> lessons;
    for (const LessonId id : kLessons) {
        lessons.push_back(
            {.id = id, .made = model_of(id).made(id), .before = model_of(id).before(id)});
    }

    std::atomic<std::size_t> disagreements{0};
    std::mutex mutex;
    // Learners are handed out one lesson-and-seed at a time. The sample that
    // gets the whole report asked of it goes first, so that it is at the front.
    const std::uint32_t sample = std::min(learners, kReportSample);
    const auto run = [&](std::uint32_t from, std::uint32_t to) {
        std::atomic<std::size_t> next{0};
        const std::size_t tasks = lessons.size() * (to - from);
        std::vector<std::jthread> workers;
        for (unsigned t = 0; t < threads; ++t) {
            workers.emplace_back([&] {
                for (std::size_t task = next++; task < tasks; task = next++) {
                    Lesson& lesson = lessons.at(task % lessons.size());
                    const auto seed = from + static_cast<std::uint32_t>(task / lessons.size());
                    const Model& model = model_of(lesson.id);
                    for (const LearnerCube& learner : learner_cubes(lesson.id, seed)) {
                        const auto truth = cube::teach::check(learner.cube, lesson.id).value();
                        const bool done = truth.verdict == Report::Verdict::Done;
                        // The model here has to agree with the engine on whole cubes.
                        const Pieces pieces = model.pieces_of(learner.cube);
                        const bool made = model.meets(pieces, lesson.made);
                        const bool nearly = !made && model.meets(pieces, lesson.before);
                        if (made != done ||
                            (!is_twist(lesson.id) &&
                             nearly != (truth.verdict == Report::Verdict::Nearly)) ||
                            !(model.cube_of(pieces) == learner.cube)) {
                            ++disagreements;
                        }
                        const Record record = examine(model, lesson, learner, truth, seed < sample);
                        const std::scoped_lock lock(mutex);
                        if (done) {
                            lesson.finished.push_back(record);
                        } else {
                            lesson.unfinished.push_back(record);
                        }
                    }
                }
            });
        }
    };
    run(0, sample);
    for (Lesson& lesson : lessons) {
        lesson.sampled = lesson.unfinished.size();
    }
    run(sample, learners);

    fmt::print(
        "{} learners a lesson. Sides: U top (3x3 yellow), D bottom (white), F front "
        "(green), R right (orange), B back (blue), L left (red).\n",
        learners);
    fmt::print("model and engine disagreed on {} whole cubes\n", disagreements.load());
    std::vector<Summary> summaries;
    for (const Lesson& lesson : lessons) {
        summaries.push_back(report(lesson));
    }

    fmt::print("\n=== Which way up (sides needed to prove 99% of finished cubes)\n");
    for (std::size_t i = 0; i < lessons.size(); ++i) {
        report_rolls(model_of(lessons.at(i).id), lessons.at(i), summaries.at(i));
    }
    for (std::size_t i = 0; i < lessons.size(); ++i) {
        if (model_of(lessons.at(i).id).size() == 2) {
            report_wrong_side(two, lessons.at(i), summaries.at(i));
        }
    }

    fmt::print("\n=== The app's full scan of the same cubes, read without a mistake\n");
    report_solved_2x2();
    for (const Lesson& lesson : lessons) {
        report_full_scan(lesson.id);
    }

    fmt::print("\n=== In short\n");
    fmt::print("  {:<22} {:>12} {:>18} {:>14}\n", "lesson", "sides for 99%", "mean for finished",
               "mean saved");
    for (const Summary& summary : summaries) {
        fmt::print("  {:<22} {:>12} {:>18.2f} {:>14.2f}\n", title(summary.lesson), summary.needed,
                   summary.mean_finished, 6.0 - summary.mean_finished);
    }
    return disagreements == 0 ? 0 : 1;
}

}  // namespace partial_check
