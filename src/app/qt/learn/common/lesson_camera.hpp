// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <cube/nxn/cube.hpp>

#include <QObject>
#include <QString>

#include <optional>

namespace cube::app {

class DirectScan;

// The camera while a lesson has it, and the learner's cube as it was last read.
//
// There is one camera and one scanner (DirectScan), and a finished scan goes to
// the solver. A scan a lesson asks for must not: it would replace the person's
// solve and write it into their history. So the lessons take the camera through
// here, and while one has it (use() is not Off) a finished scan comes here
// instead (AppControllers decides, in the one place a scan is passed on), and
// only the lessons' own HeldCube follows what the camera sees.
//
// A screen does not call scan(), watch() or stop() itself: it asks AppState
// (useLessonCamera), which also knows about the permission screen and stops the
// camera when the lesson is left.
class LessonCamera : public QObject {
    Q_OBJECT
    Q_PROPERTY(Use use READ use NOTIFY useChanged)
    // Whether a lesson has read the learner's cube since Learn was opened.
    Q_PROPERTY(bool hasCube READ hasCube NOTIFY cubeChanged)

public:
    enum Use {
        Off,    // no lesson has the camera
        Scan,   // reading the learner's cube
        Watch,  // following the turns of a cube already read
    };
    Q_ENUM(Use)

    explicit LessonCamera(DirectScan& scan, QObject* parent = nullptr);

    [[nodiscard]] Use use() const noexcept { return use_; }
    [[nodiscard]] bool hasCube() const noexcept { return cube_.has_value(); }
    // The learner's cube as the last lesson scan read it, if one has. It is
    // forgotten on leaving Learn: someone else may have had the cube since.
    [[nodiscard]] const std::optional<cube::nxn::NCube>& cube() const noexcept { return cube_; }

    // Opens the camera and reads a cube of `size`: cubeScanned once it has.
    Q_INVOKABLE void scan(const QString& deviceId, int size);
    // Keeps (or opens) the camera to follow turns; LessonHeld says what it sees.
    Q_INVOKABLE void watch(const QString& deviceId);
    // Camera off. The cube that was read is kept. Does nothing if no lesson has
    // the camera.
    Q_INVOKABLE void stop();
    // Camera off, and what the lessons read is forgotten: leaving Learn, or a
    // change of learner.
    Q_INVOKABLE void forget();

    // Records who has the camera without touching a device: what scan(),
    // watch() and stop() do first, and what a test without a camera uses.
    void setUse(Use use);
    // The scan that has just finished is this lesson's: keeps its cube.
    void takeScan();
    // Keeps the cube a lesson worked out from a scan that cannot finish
    // (LessonCheck, on a 2x2 whose sides fit several ways). Given nothing, when
    // the cube is still not known, it forgets the one before, which is no longer
    // the cube in the learner's hand. Not a scan finishing: no cubeScanned.
    void keepCube(std::optional<cube::nxn::NCube> cube);

signals:
    void useChanged();
    void cubeChanged();
    // A scan a lesson asked for has read a cube: cube().
    void cubeScanned();

private:
    DirectScan& scan_;
    Use use_ = Off;
    // The scanner holds something a lesson put there.
    bool used_ = false;
    std::optional<cube::nxn::NCube> cube_;
};

}  // namespace cube::app
