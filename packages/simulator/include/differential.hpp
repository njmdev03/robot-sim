#ifndef DIFFERENTIAL_HPP_
#define DIFFERENTIAL_HPP_

#include "pose.hpp"
#include "vector.hpp"

struct DifferentialChassis {
    Pose2D<double> position = {0, 0, 0};

    double leftPower = 0;
    double rightPower = 0;

    double posUnitsPerVel = 1.0;
    double radPerVel = 0.01;

    double trackWidth = 1.0;
    Vector2<double> centerOfRotation = {0, 0};

    DifferentialChassis(double trackWidth, Vector2<double> centerOfRotation);

    DifferentialChassis(double trackWidth, Vector2<double> centerOfRotation, Pose2D<double> position);

    DifferentialChassis(double trackWidth, Vector2<double> centerOfRotation, Pose2D<double> position, double posUnitsPerVel, double radPerVel);

    Pose2D<double> getPosition();

    void tankDrive(double left, double right);

    void arcadeDrive(double drive, double turn);

    void update();
};

#endif