#include "differential.hpp"
#include "range.hpp"
#include "vector.hpp"

DifferentialChassis::DifferentialChassis(
    double trackWidth,
    Vector2<double> centerOfRotation
):
trackWidth(trackWidth),
centerOfRotation(centerOfRotation) {}

DifferentialChassis::DifferentialChassis(
    double trackWidth,
    Vector2<double> centerOfRotation,
    Pose2D<double> position
):
trackWidth(trackWidth),
centerOfRotation(centerOfRotation),
position(position) {}

DifferentialChassis::DifferentialChassis(
    double trackWidth,
    Vector2<double> centerOfRotation,
    Pose2D<double> position,
    double posUnitsPerVel,
    double radPerVel
):
trackWidth(trackWidth),
centerOfRotation(centerOfRotation),
position(position),
posUnitsPerVel(posUnitsPerVel),
radPerVel(radPerVel) {}

Pose2D<double> DifferentialChassis::getPosition() {
    return position;
}

void DifferentialChassis::tankDrive(double left, double right) {
    left = range::clip<double> ( left, -1.0, 1.0 );
    right = range::clip<double> ( right, -1.0, 1.0 );

    leftPower = left;
    rightPower = right;
}

void DifferentialChassis::arcadeDrive(double drive, double turn) {
    drive = range::clip<double> ( drive, -1.0, 1.0 );
    turn = range::clip<double> ( turn, -1.0, 1.0 );

    double left = range::clip<double> (drive + turn, -1.0, 1.0);
    double right = range::clip<double> (drive - turn, -1.0, 1.0);

    leftPower = left;
    rightPower = right;
}

void DifferentialChassis::update() {
    double leftVel = leftPower * posUnitsPerVel;
    double rightVel = rightPower * posUnitsPerVel;

    Vector2<double> displacement = {leftVel, rightVel};

    double angularDisplacement = ( leftVel + rightVel ) / trackWidth;

    position.x += displacement.x;
    position.y += displacement.y;
    position.h += angularDisplacement;
}