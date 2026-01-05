#include <iostream>
#include <SFML/Graphics.hpp>
#include "KinematicData.h"
#include "SteeringOutput.h"
#include <cmath>

using namespace std;


sf::Vector2f position = sf::Vector2f(0.f, 0.f);
sf::Vector2f velocity = sf::Vector2f(0.f, 0.f);
float orientation = 0;
float rotation = 0; //angular velocity

sf::Sprite sprite;


//default constructor
KinematicData::KinematicData(/* args */){

}

KinematicData::KinematicData(sf::Sprite sprite){
    this->sprite = sprite;
}

void KinematicData::setSprite(sf::Sprite newSprite){
    this->sprite = newSprite;
    this->position = newSprite.getPosition();
    this->rotation = newSprite.getRotation();
}


void KinematicData::setPosition(sf::Vector2f position){
    this->position = position;
    sprite.setPosition(position);
}
void KinematicData::KinematicData::setVelocity(sf::Vector2f velocity){
    this->velocity = velocity;
}
void KinematicData::setOrientation(float orientation){
    this->orientation = orientation;
    sprite.setRotation(orientation);
}
void KinematicData::setRotation(float rotation){
    this->rotation = rotation;
}

sf::Vector2f KinematicData::getPosition(){
    return position;
}
sf::Vector2f KinematicData::getVelocity(){
    return velocity;
}
float KinematicData::getOrientation(){
    return orientation;
}
float KinematicData::getRotation(){
    return rotation;
}
sf::Sprite KinematicData::getSprite(){
    return this->sprite;
}

float vectorLength(sf::Vector2f& v) {
    return sqrt((v.x * v.x) + (v.y * v.y));
}

sf::Vector2f normalizeVector(sf::Vector2f& v) {
    float length = vectorLength(v);
    if (length != 0) {
        return sf::Vector2f((v.x / length), (v.y / length));
    } else {
        // Handling case where vector has zero length
        return v;
    }
}

void KinematicData::updateSpriteBySteeringOutput(SteeringOutput steeringOutput, float deltaTime){

    // Get difference in velocity of target(mouse) and character(sprite)
    sf::Vector2f linearAcceleration = steeringOutput.getLinear();

    //update sprite velocity to match the target(mouse) velocity
    this->velocity += (linearAcceleration * deltaTime) ; 

    // float maxVelocity = 15.f;
    // if(vectorLength(velocity) > maxVelocity){
    //     velocity = normalizeVector(velocity);
    //     velocity *= maxVelocity;
    // }

    //get difference in angulaar velocity of target(mouse) and character(sprite)
    float angularAcceleration = steeringOutput.getAngular();

    //update sprite angular velocity to match target(mouse) angular rotation
    this->rotation += angularAcceleration * deltaTime;
}


void KinematicData::updateSpritePositionOrientation(float deltaTime){
    //update position of sprite
    // position.x += velocity.x;
    // position.y += velocity.y;

    // sprite.move(velocity.x, velocity.y);

    this->orientation += (rotation * deltaTime);
    sprite.setRotation(orientation);
    this->orientation = orientation;

    this->position += (velocity * deltaTime);
    sprite.setPosition(position);
}

