#ifndef HOLONOMIC_HPP_
#define HOLONOMIC_HPP_

#include "pose.hpp"

struct HolonomicChassis {
    Pose2D<double> position = {0, 0, 0};

    double posUnitsPerVel = 1.0;
    double radPerVel = 0.01;

    Pose2D<double> velocity = {0, 0, 0};

    HolonomicChassis();

    HolonomicChassis(Pose2D<double> position);

    HolonomicChassis(Pose2D<double> position, double posUnitsPerVel, double radPerVel);

    Pose2D<double> getPosition();

    void control(double x, double y, double h);

    void fcControl(double x, double y, double h);

    void update();
};

#endif