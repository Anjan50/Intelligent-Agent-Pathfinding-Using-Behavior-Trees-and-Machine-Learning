#ifndef KINEMATICDATA_H
#define KINEMATICDATA_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include "SteeringOutput.h"
// #pragma once

using namespace std;

class KinematicData
{

public:

    sf::Vector2f position;
    sf::Vector2f velocity;
    float orientation;
    float rotation; //angular velocity

    sf::Sprite sprite;

    KinematicData(/* args */);

    KinematicData(sf::Sprite sprite);

    void setSprite(sf::Sprite newSprite);

    void setPosition(sf::Vector2f position);
    void setVelocity(sf::Vector2f velocity);
    void setOrientation(float orientation);
    void setRotation(float rotation);

    sf::Vector2f getPosition();
    sf::Vector2f getVelocity();
    float getOrientation();
    float getRotation();
    sf::Sprite getSprite();


    void updateSpriteBySteeringOutput(SteeringOutput steeringOutput, float deltaTime);
    void updateSpritePositionOrientation(float deltaTime);
    

};

#endif // KINEMATICDATA_H
