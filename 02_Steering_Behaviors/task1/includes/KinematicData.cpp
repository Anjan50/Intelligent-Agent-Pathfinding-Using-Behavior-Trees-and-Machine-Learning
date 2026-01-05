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

float maxSpeed = 2500.f;

sf::Sprite sprite;

//default constructor
KinematicData::KinematicData(/* args */){

}

KinematicData::KinematicData(sf::Sprite sprite){
    this->sprite = sprite;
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
    return sprite;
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
    sf::Vector2f acceleration = steeringOutput.getLinear();

    //update sprite velocity to match the target(mouse) velocity
    velocity += (acceleration * deltaTime); 
    

    //get difference in angular velocity of target(mouse) and character(sprite)
//     float angularDiff = (steeringOutput.getAngular() * deltaTime);

//     //update sprite angular velocity to match target(mouse) angular rotation
//     rotation += angularDiff;

}


void KinematicData::updateSpritePositionOrientation(float deltaTime){
    //update position of sprite
    // position.x += velocity.x;
    // position.y += velocity.y;

    sf::Vector2f linearSpeed = velocity * deltaTime;
    float reqSpeed = vectorLength(linearSpeed);

    if(reqSpeed > maxSpeed){
        linearSpeed = normalizeVector(linearSpeed);
        linearSpeed *= maxSpeed;
    }

    position = sprite.getPosition();
    position += (linearSpeed); 

    sprite.setPosition(position.x, position.y);

    // // sprite.setPosition(position);

    // //update orientation of sprite
    
    // sprite.rotate(rotation);
}

