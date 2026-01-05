#ifndef STEERINGBEHAVIOR_H
#define STEERINGBEHAVIOR_H


#include <iostream>
#include <SFML/Graphics.hpp>
#include "SteeringOutput.h"
#include "KinematicData.h"
#pragma once

using namespace std;

class SteeringBehavior {
public:
    virtual SteeringOutput computeSteering(KinematicData* spriteData, KinematicData* targetData) = 0;
};

#endif // STEERINGBEHAVIOR_H
