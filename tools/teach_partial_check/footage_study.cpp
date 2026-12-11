// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// How well one side reads once the cube's colours are known, on recorded scans
// of a real 3x3.
//
// Each session is first scanned whole, as the app does it, which gives its
// colours. Then every stretch of eight steady reads of one side (what the scan
// asks of a side before it counts it) is read again sticker by sticker, each
// sticker taken to be whichever of six known colours it is nearest - with the
// session's own colours, and with every other session's, which is what a check
// has to do with colours learned earlier. truth.txt says what the cube was.
//
// It prints numbers only. The recordings show whoever held the cube and stay
// out of the repository.
#include "studies.hpp"

#include <cube/solver/cube.hpp>
#include <cube/solver/outside_view.hpp>
#include <cube/solver/scan_assembly.hpp>
#include <cube/vision/corner_view.hpp>
#include <cube/vision/direct_scan.hpp>
#include <cube/vision/prepared_frame.hpp>
#include <cube/vision/read_set.hpp>
#include <cube/vision/side_grid.hpp>

#include <opencv2/imgcodecs.hpp>

#include <fmt/format.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <map>
#include <optional>
#include <string>

namespace partial_check {

namespace {

namespace fs = std::filesystem;
using cube::solver::Color;
using cube::solver::Face;
using cube::vision::SessionColours;
using cube::vision::SideRead;
using cube::vision::SideScan;

using Side = std::array<Color, 9>;

constexpr std::string_view kLetters = "WYGBOR";

// One side read from eight frames or more.
struct Window {
    std::vector<cv::Vec3f> lab;
    int found = 0;  // stickers found in most of the frames
    // The first window of its hold: what a check would go by.
    bool first_of_hold = false;
    // From frames after the whole scan had finished, so none of them went into
    // the colours: a later check in the same sitting.
    bool after_scan = false;
    // What the cube has there, in the order the camera saw it.
    Side truth{};
};

struct Session {
    std::string name;
    std::size_t frames = 0;
    std::size_t frames_read = 0;
    std::optional<SessionColours> colours{};
    std::array<Side, 6> sides{};
    bool labelled = false;
    std::optional<bool> scan_matches{};
    // Seconds from the first frame to each side counting, and to the cube.
    std::vector<double> side_at{};
    std::optional<double> cube_at{};
    std::vector<Window> windows{};
    // Steady single frames: how many, and how many had all nine right.
    std::vector<std::vector<cv::Vec3f>> frames_steady{};
};

[[nodiscard]] std::vector<fs::path> frames_of(const fs::path& session) {
    std::vector<fs::path> frames;
    for (const auto& entry : fs::directory_iterator(session)) {
        const std::string name = entry.path().filename().string();
        if (entry.is_regular_file() && name.starts_with("rec_") && name.ends_with(".jpg")) {
            frames.push_back(entry.path());
        }
    }
    std::ranges::sort(frames);
    return frames;
}

// The time of each frame in milliseconds from index.csv, by file number.
[[nodiscard]] std::map<long, long long> times_of(const fs::path& session) {
    std::map<long, long long> times;
    std::ifstream in(session / "index.csv");
    std::string line;
    std::getline(in, line);
    while (std::getline(in, line)) {
        const std::size_t first = line.find(',');
        if (first == std::string::npos) {
            continue;
        }
        // The file for pass n is rec_%06d of n % 3600 (docs/recording-format.md).
        times[std::strtol(line.c_str(), nullptr, 10) % 3600] =
            std::strtoll(line.c_str() + first + 1, nullptr, 10);
    }
    return times;
}

// truth.txt: six words of nine letters, one a side, in any order and turn.
[[nodiscard]] std::optional<cube::solver::Cube> truth_of(const fs::path& session) {
    std::ifstream in(session / "truth.txt");
    std::array<std::array<cube::model::Facelet, 9>, 6> sides{};
    for (auto& side : sides) {
        std::string word;
        if (!(in >> word) || word.size() != 9) {
            return std::nullopt;
        }
        for (std::size_t i = 0; i < 9; ++i) {
            using cube::model::FacetColor;
            constexpr std::array kColours = {FacetColor::white,  FacetColor::yellow,
                                             FacetColor::green,  FacetColor::blue,
                                             FacetColor::orange, FacetColor::red};
            const std::size_t at = kLetters.find(word[i]);
            if (at == std::string_view::npos) {
                return std::nullopt;
            }
            side.at(i) = cube::model::Facelet{kColours.at(at), 1.0F};
        }
    }
    const auto cube = cube::solver::assemble_scanned_faces(sides);
    return cube.has_value() ? std::optional(*cube) : std::nullopt;
}

[[nodiscard]] Color nearest(const SessionColours& colours, const cv::Vec3f& lab) {
    std::size_t best = 0;
    float distance = std::numeric_limits<float>::max();
    for (std::size_t i = 0; i < colours.size(); ++i) {
        if (const float d = cube::vision::colour_distance(lab, colours.at(i)); d < distance) {
            distance = d;
            best = i;
        }
    }
    return static_cast<Color>(best);
}

[[nodiscard]] int wrong_stickers(const std::vector<cv::Vec3f>& lab, const Side& truth,
                                 const SessionColours& colours) {
    int wrong = 0;
    for (std::size_t i = 0; i < truth.size(); ++i) {
        wrong += nearest(colours, lab.at(i)) != truth.at(i) ? 1 : 0;
    }
    return wrong;
}

// Which side of the cube a read is, and which way up: the one its colours are
// closest to, in the session's own.
[[nodiscard]] Side side_shown(const Session& session, const std::vector<cv::Vec3f>& lab) {
    Side best{};
    float least = std::numeric_limits<float>::max();
    for (const Side& side : session.sides) {
        for (int roll = 0; roll < 4; ++roll) {
            Side turned{};
            for (std::size_t i = 0; i < 9; ++i) {
                turned.at(cube::vision::rolled_cell(3, roll, i)) = side.at(i);
            }
            float total = 0.0F;
            for (std::size_t i = 0; i < 9; ++i) {
                total += cube::vision::colour_distance(
                    lab.at(i), session.colours->at(static_cast<std::size_t>(turned.at(i))));
            }
            if (total < least) {
                least = total;
                best = turned;
            }
        }
    }
    return best;
}

// Whether two reads are of different things: two stickers or more well apart.
[[nodiscard]] bool differ(const std::vector<cv::Vec3f>& a, const std::vector<cv::Vec3f>& b) {
    int apart = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        apart += cube::vision::colour_distance(a.at(i), b.at(i)) > 10.0F ? 1 : 0;
    }
    return apart > 1;
}

// Collects steady reads into windows, a hold at a time.
class Windows {
public:
    explicit Windows(Session& session) : session_(session) {}

    void add(const std::optional<SideRead>& read, float interval_ms, bool after_scan) {
        if (after_scan && !after_scan_) {
            // No window straddles the end of the scan.
            after_scan_ = true;
            start_again();
        }
        if (!read) {
            previous_.reset();
            return;
        }
        const cv::Point2f centre = cube::vision::steady_point(*read);
        const bool steady =
            previous_ && std::hypot(centre.x - previous_->x, centre.y - previous_->y) <
                             cube::vision::kSteadyFraction *
                                 cube::vision::interval_scale(interval_ms) * read->pitch;
        previous_ = centre;
        if (!steady) {
            return;
        }
        session_.frames_steady.push_back(read->lab);
        if (held_.empty() || differ(held_, read->lab)) {
            held_ = read->lab;
            new_hold_ = true;
            start_again();
        }
        reads_.add(read->lab);
        for (std::size_t i = 0; i < found_.size(); ++i) {
            found_.at(i) += read->found.at(i) ? 1U : 0U;
        }
        if (reads_.size() < SideScan::kMinReads) {
            return;
        }
        Window window{
            .lab = reads_.median(), .first_of_hold = new_hold_, .after_scan = after_scan_};
        window.found = static_cast<int>(std::ranges::count_if(
            found_, [](std::size_t n) { return n * 2 > SideScan::kMinReads; }));
        session_.windows.push_back(std::move(window));
        new_hold_ = false;
        start_again();
    }

private:
    void start_again() {
        reads_ = cube::vision::ReadSet{};
        found_ = {};
    }

    Session& session_;
    std::optional<cv::Point2f> previous_;
    std::vector<cv::Vec3f> held_;
    cube::vision::ReadSet reads_;
    std::array<std::size_t, 9> found_{};
    bool new_hold_ = true;
    bool after_scan_ = false;
};

[[nodiscard]] Session load(const fs::path& path) {
    Session session{.name = path.filename().string()};
    const std::vector<fs::path> frames = frames_of(path);
    const std::map<long, long long> times = times_of(path);
    session.frames = frames.size();

    SideScan scan;
    Windows windows(session);
    std::optional<cube::vision::ScannedCube> scanned;
    std::optional<long long> first;
    std::optional<long long> previous;
    for (const fs::path& frame : frames) {
        const long number =
            std::strtol(frame.filename().string().substr(4, 6).c_str(), nullptr, 10);
        const auto time = times.find(number);
        float interval = 0.0F;
        double seconds = 0.0;
        if (time != times.end()) {
            first = first.value_or(time->second);
            interval = previous ? static_cast<float>(time->second - *previous) : 0.0F;
            previous = time->second;
            seconds = static_cast<double>(time->second - *first) / 1000.0;
        }
        const auto prepared =
            cube::vision::prepare_frame(cv::imread(frame.string(), cv::IMREAD_COLOR));
        const std::optional<SideRead> read =
            prepared ? cube::vision::read_side(*prepared) : std::nullopt;
        session.frames_read += read ? 1U : 0U;
        windows.add(read, interval, scanned.has_value());
        if (scanned) {
            continue;
        }
        // The scan, as DirectScan::processFrame runs it.
        scan.add(read, interval);
        if (!read && prepared) {
            scan.add_corner(cube::vision::read_corner(*prepared), interval);
        }
        const std::size_t sides = scan.sides().size();
        while (session.side_at.size() < sides) {
            session.side_at.push_back(seconds);
        }
        if (sides == 6) {
            if (const auto result = scan.scanned(); result) {
                scanned = *result;
                session.cube_at = seconds;
            }
        }
    }

    const auto truth = truth_of(path);
    session.labelled = truth.has_value();
    if (scanned) {
        session.colours = scanned->colours;
        if (truth) {
            session.scan_matches = *truth == scanned->cube;
        }
        const cube::solver::Cube& cube = truth ? *truth : scanned->cube;
        for (const Face face : cube::solver::kAllFaces) {
            session.sides.at(static_cast<std::size_t>(face)) =
                cube::solver::outside_view(cube, face);
        }
        return session;
    }
    // No cube (its sides fit more than one): the sides it named will do, each
    // as it was first seen.
    const cube::vision::ScanDiagnosis diagnosis = scan.diagnose();
    if (!diagnosis.naming || diagnosis.sides.size() != 6) {
        return session;
    }
    std::array<std::array<std::vector<float>, 3>, 6> samples;
    for (std::size_t side = 0; side < 6; ++side) {
        for (std::size_t cell = 0; cell < 9; ++cell) {
            using cube::model::FacetColor;
            const FacetColor name = diagnosis.naming->faces.at(side).at(cell).color;
            Color colour = Color::White;
            switch (name) {
                case FacetColor::white:
                    colour = Color::White;
                    break;
                case FacetColor::yellow:
                    colour = Color::Yellow;
                    break;
                case FacetColor::green:
                    colour = Color::Green;
                    break;
                case FacetColor::blue:
                    colour = Color::Blue;
                    break;
                case FacetColor::orange:
                    colour = Color::Orange;
                    break;
                case FacetColor::red:
                    colour = Color::Red;
                    break;
                case FacetColor::unknown:
                    return session;
            }
            session.sides.at(side).at(cell) = colour;
            for (int channel = 0; channel < 3; ++channel) {
                samples.at(static_cast<std::size_t>(colour))
                    .at(static_cast<std::size_t>(channel))
                    .push_back(diagnosis.sides.at(side).lab.at(cell)(channel));
            }
        }
    }
    SessionColours colours{};
    for (std::size_t colour = 0; colour < 6; ++colour) {
        for (std::size_t channel = 0; channel < 3; ++channel) {
            std::vector<float>& values = samples.at(colour).at(channel);
            if (values.empty()) {
                return session;
            }
            std::ranges::sort(values);
            colours.at(colour)(static_cast<int>(channel)) = values.at(values.size() / 2);
        }
    }
    session.colours = colours;
    session.labelled = false;
    return session;
}

[[nodiscard]] double percent(std::size_t part, std::size_t whole) {
    return whole == 0 ? 0.0 : 100.0 * static_cast<double>(part) / static_cast<double>(whole);
}

// The best a check could be expected to do without new ideas: starting from
// the colours learned earlier, let the stickers of all the sides it has been
// shown move them (each sticker to its nearest colour, each colour to the mean
// of its stickers, until that settles).
[[nodiscard]] SessionColours refitted(const std::vector<const Window*>& shown,
                                      SessionColours colours) {
    for (int round = 0; round < 10; ++round) {
        std::array<cv::Vec3f, 6> sums{};
        std::array<int, 6> counts{};
        for (const Window* window : shown) {
            for (const cv::Vec3f& lab : window->lab) {
                const auto colour = static_cast<std::size_t>(nearest(colours, lab));
                sums.at(colour) += lab;
                ++counts.at(colour);
            }
        }
        for (std::size_t colour = 0; colour < colours.size(); ++colour) {
            if (counts.at(colour) > 0) {
                colours.at(colour) =
                    sums.at(colour) * (1.0F / static_cast<float>(counts.at(colour)));
            }
        }
    }
    return colours;
}

// Five different sides of one session read with another's colours: how often
// every one of the 45 stickers comes out right, as they were learned and after
// refitting.
void report_five_sides(const std::vector<Session>& sessions) {
    std::size_t tries = 0;
    std::size_t as_learned = 0;
    std::size_t after_refit = 0;
    for (std::size_t r = 0; r < sessions.size(); ++r) {
        const Session& read = sessions.at(r);
        if (!read.labelled) {
            continue;
        }
        // The first window that showed each of the cube's sides.
        std::map<std::string, const Window*> sides;
        for (const Window& window : read.windows) {
            Side turned = window.truth;
            std::string key;
            // The same side whichever way up it was shown.
            for (int roll = 0; roll < 4; ++roll) {
                Side other{};
                for (std::size_t i = 0; i < 9; ++i) {
                    other.at(cube::vision::rolled_cell(3, roll, i)) = turned.at(i);
                }
                std::string text;
                for (const Color colour : other) {
                    text += kLetters[static_cast<std::size_t>(colour)];
                }
                key = key.empty() ? text : std::min(key, text);
            }
            sides.try_emplace(key, &window);
        }
        if (sides.size() != 6) {
            continue;
        }
        for (std::size_t c = 0; c < sessions.size(); ++c) {
            if (c == r || !sessions.at(c).labelled) {
                continue;
            }
            for (std::size_t left_out = 0; left_out < 6; ++left_out) {
                std::vector<const Window*> five;
                std::size_t i = 0;
                for (const auto& [key, window] : sides) {
                    if (i++ != left_out) {
                        five.push_back(window);
                    }
                }
                const auto all_right = [&five](const SessionColours& colours) {
                    return std::ranges::all_of(five, [&colours](const Window* window) {
                        return wrong_stickers(window->lab, window->truth, colours) == 0;
                    });
                };
                ++tries;
                as_learned += all_right(*sessions.at(c).colours) ? 1U : 0U;
                after_refit += all_right(refitted(five, *sessions.at(c).colours)) ? 1U : 0U;
            }
        }
    }
    fmt::print(
        "\nFive sides of one labelled session read with another's colours ({} tries):\n"
        "  all 45 stickers right with the colours as learned: {:.1f}%\n"
        "  after refitting them to the five sides shown:      {:.1f}%\n",
        tries, percent(as_learned, tries), percent(after_refit, tries));
}

struct Score {
    std::size_t sides = 0;
    std::size_t sides_right = 0;
    std::size_t stickers = 0;
    std::size_t stickers_wrong = 0;
    std::size_t centres_wrong = 0;
    std::map<std::string, std::size_t> confused;

    void add(const std::vector<cv::Vec3f>& lab, const Side& truth, const SessionColours& colours) {
        const int wrong = wrong_stickers(lab, truth, colours);
        ++sides;
        sides_right += wrong == 0 ? 1U : 0U;
        stickers += 9;
        stickers_wrong += static_cast<std::size_t>(wrong);
        for (std::size_t i = 0; i < 9; ++i) {
            const Color read = nearest(colours, lab.at(i));
            if (read != truth.at(i)) {
                ++confused[fmt::format("{} read {}",
                                       kLetters[static_cast<std::size_t>(truth.at(i))],
                                       kLetters[static_cast<std::size_t>(read)])];
                centres_wrong += i == 4 ? 1U : 0U;
            }
        }
    }
};

}  // namespace

int run_footage(const std::vector<fs::path>& paths) {
    std::vector<Session> sessions;
    for (const fs::path& path : paths) {
        Session session = load(path);
        if (session.colours) {
            for (Window& window : session.windows) {
                window.truth = side_shown(session, window.lab);
            }
        }
        fmt::print("{}: {} frames, a side read in {:.0f}%; truth {}; whole scan {}\n", session.name,
                   session.frames, percent(session.frames_read, session.frames),
                   session.labelled ? "from truth.txt" : "the scan's own reading, unchecked",
                   !session.colours        ? "gave no colours"
                   : !session.cube_at      ? "named six sides but could not settle one cube"
                   : !session.scan_matches ? "gave a cube"
                   : *session.scan_matches ? "gave the true cube"
                                           : "gave a WRONG cube");
        std::string times;
        for (const double at : session.side_at) {
            times += fmt::format(" {:.1f}", at);
        }
        fmt::print("  seconds until the 1st, 2nd... side counted:{}; the cube: {}\n", times,
                   session.cube_at ? fmt::format("{:.1f}", *session.cube_at) : "-");
        std::size_t whole = 0;
        std::size_t holds = 0;
        for (const Window& window : session.windows) {
            if (window.first_of_hold) {
                ++holds;
                whole += window.found == 9 ? 1U : 0U;
            }
        }
        fmt::print(
            "  {} windows of eight steady reads in {} holds; all nine stickers found in "
            "{:.0f}% of holds\n",
            session.windows.size(), holds, percent(whole, holds));
        if (session.colours) {
            std::string colours;
            for (std::size_t i = 0; i < session.colours->size(); ++i) {
                const cv::Vec3f& lab = session.colours->at(i);
                colours +=
                    fmt::format("  {} {:.0f},{:.0f},{:.0f}", kLetters[i], lab(0), lab(1), lab(2));
            }
            fmt::print("  its colours (L,a,b):{}\n", colours);
        }
        sessions.push_back(std::move(session));
    }
    std::erase_if(sessions, [](const Session& s) { return !s.colours || s.windows.empty(); });

    fmt::print("\nSides read with every sticker right, by whose colours were used\n");
    fmt::print("(first window of each hold; in brackets, every window)\n");
    fmt::print("{:<24}", "read \\ colours from");
    for (std::size_t i = 0; i < sessions.size(); ++i) {
        fmt::print(" {:>13}", fmt::format("#{}", i + 1));
    }
    fmt::print("\n");
    for (std::size_t r = 0; r < sessions.size(); ++r) {
        const Session& read = sessions.at(r);
        fmt::print("#{} {:<21}", r + 1, read.name.substr(0, 21));
        for (const Session& from : sessions) {
            Score first;
            Score all;
            for (const Window& window : read.windows) {
                all.add(window.lab, window.truth, *from.colours);
                if (window.first_of_hold) {
                    first.add(window.lab, window.truth, *from.colours);
                }
            }
            fmt::print(" {:>5.0f}% ({:>3.0f}%)", percent(first.sides_right, first.sides),
                       percent(all.sides_right, all.sides));
        }
        fmt::print("\n");
    }

    // Which reads count: each frame by itself, every window of eight, or only
    // the windows from after the scan.
    enum class Reads : std::uint8_t { frames, windows, after_scan };
    const auto total = [&](std::string_view label, const auto& wanted, Reads which) {
        Score score;
        for (std::size_t r = 0; r < sessions.size(); ++r) {
            for (std::size_t c = 0; c < sessions.size(); ++c) {
                if (!wanted(r, c)) {
                    continue;
                }
                const Session& read = sessions.at(r);
                if (which == Reads::frames) {
                    for (const auto& lab : read.frames_steady) {
                        score.add(lab, side_shown(read, lab), *sessions.at(c).colours);
                    }
                    continue;
                }
                for (const Window& window : read.windows) {
                    if (which == Reads::windows || window.after_scan) {
                        score.add(window.lab, window.truth, *sessions.at(c).colours);
                    }
                }
            }
        }
        if (score.sides == 0) {
            return;
        }
        fmt::print(
            "  {:<44} {:>6} reads  sides right {:6.2f}%  stickers wrong {:6.3f}%  centres "
            "wrong {:6.3f}%\n",
            label, score.sides, percent(score.sides_right, score.sides),
            percent(score.stickers_wrong, score.stickers),
            percent(score.centres_wrong, score.sides));
        std::vector<std::pair<std::size_t, std::string>> worst;
        for (const auto& [what, count] : score.confused) {
            worst.emplace_back(count, what);
        }
        std::ranges::sort(worst, std::greater<>{});
        if (!worst.empty()) {
            fmt::print("    most often:");
            for (std::size_t i = 0; i < std::min<std::size_t>(4, worst.size()); ++i) {
                fmt::print("  {} x{}", worst.at(i).second, worst.at(i).first);
            }
            fmt::print("\n");
        }
    };
    fmt::print("\nOver all labelled sessions (truth.txt)\n");
    const auto labelled = [&](std::size_t i) { return sessions.at(i).labelled; };
    const auto own = [&](std::size_t r, std::size_t c) { return r == c && labelled(r); };
    total("own colours, eight reads", own, Reads::windows);
    total("own colours, eight reads, after the scan", own, Reads::after_scan);
    total("own colours, one frame", own, Reads::frames);
    total(
        "another labelled session's colours, eight reads",
        [&](std::size_t r, std::size_t c) { return r != c && labelled(r) && labelled(c); },
        Reads::windows);
    total(
        "an unlabelled session's colours, eight reads",
        [&](std::size_t r, std::size_t c) { return labelled(r) && !labelled(c); }, Reads::windows);
    fmt::print("Over the unlabelled sessions (checked against their own scan)\n");
    total(
        "own colours, eight reads",
        [&](std::size_t r, std::size_t c) { return r == c && !labelled(r); }, Reads::windows);
    total(
        "a labelled session's colours, eight reads",
        [&](std::size_t r, std::size_t c) { return !labelled(r) && labelled(c); }, Reads::windows);
    report_five_sides(sessions);
    return 0;
}

}  // namespace partial_check
