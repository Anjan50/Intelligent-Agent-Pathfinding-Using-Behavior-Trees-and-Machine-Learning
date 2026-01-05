#include <iostream>
#include <SFML/Graphics.hpp>
#include "SteeringOutput.h"

using namespace std;

sf::Vector2f linear = sf::Vector2f(0.f, 0.f);
float angular = 0.f; 

//default constructor
SteeringOutput::SteeringOutput(/* args */){
    
}

SteeringOutput::SteeringOutput(sf::Vector2f linear, float angular){
    this->linear = linear;
    this->angular = angular;
}

sf::Vector2f SteeringOutput::getLinear(){
    return linear;
}
float SteeringOutput::getAngular(){
    return angular;
}

void SteeringOutput::setLinear(sf::Vector2f linear){
    this->linear = linear;
}
void SteeringOutput::setAngular(float angular){
    this->angular = angular;
}
