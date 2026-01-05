#ifndef STEERINGOUTPUT_H
#define STEERINGOUTPUT_H

#include <iostream>
#include <SFML/Graphics.hpp>
// #pragma once

using namespace std;

class SteeringOutput
{
private:
    /* data */
public:
    sf::Vector2f linear = sf::Vector2f(0.f, 0.f);
    float angular = 0.f; 

    SteeringOutput(/* args */);
    SteeringOutput(sf::Vector2f linear, float angular);

    sf::Vector2f getLinear();
    float getAngular();

    void setLinear(sf::Vector2f linear);
    void setAngular(float angular);
};

#endif // STEERINGBEHAVIOR_H
