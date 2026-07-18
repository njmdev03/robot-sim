#include "holonomic.hpp"
#include "range.hpp"
#include <cmath>

HolonomicChassis::HolonomicChassis() {}

HolonomicChassis::HolonomicChassis(Pose2D<double> position) {
    this->position = position;
}

HolonomicChassis::HolonomicChassis(Pose2D<double> position, double posUnitsPerVel, double radPerVel) {
    this->position = position;
    this->posUnitsPerVel = posUnitsPerVel;
    this->radPerVel = radPerVel;
}

Pose2D<double> HolonomicChassis::getPosition() {
    return this->position;
}

void HolonomicChassis::control(double x, double y, double h) {
    x = range::clip<double> ( x, -1.0, 1.0 );
    y = range::clip<double> ( y, -1.0, 1.0 );
    h = range::clip<double> ( h, -1.0, 1.0 );

    double r = std::sqrt( pow( x, 2 ) + std::pow( y, 2 ) );
    double theta = std::atan2(y, x);

    double correctedTheta = theta + position.h;

    double correctedX = r * std::cos(correctedTheta);
    double correctedY = r * std::sin(correctedTheta);

    fcControl(correctedX, correctedY, h);
}

void HolonomicChassis::fcControl(double x, double y, double h) {
    x = range::clip<double> ( x, -1.0, 1.0 );
    y = range::clip<double> ( y, -1.0, 1.0 );
    h = range::clip<double> ( h, -1.0, 1.0 );

    velocity.x = x;
    velocity.y = y;
    velocity.h = h;
}

void HolonomicChassis::update() {
    position.x += velocity.x * posUnitsPerVel;
    position.y += velocity.y * posUnitsPerVel;

    position.h += velocity.h * radPerVel;
    position.h = ( fmod( position.h + 180.0, 360.0 ) - 180 );

    velocity.x = 0;
    velocity.y = 0;
    velocity.h = 0;
}
