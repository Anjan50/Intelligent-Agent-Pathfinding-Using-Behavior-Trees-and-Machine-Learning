#include <iostream>
#include "includes/KinematicData.h"
#include <SFML/Graphics.hpp>
#include "includes/SteeringOutput.h"
#include "includes/SteeringBehavior.h"
#include <cmath>


using namespace std;

class PositionMatching : public SteeringBehavior {
public:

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

    float vectorDistance(sf::Vector2f p1, sf::Vector2f p2) {
        return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
    }


    // virtual SteeringOutput computeSteering() const = 0;
    SteeringOutput computeSteering(KinematicData* spriteData, KinematicData* targetData) override{
        
        //logic for Velocity Matching
        SteeringOutput output;


        float maxAcceleration = 650.f;
        float maxSpeed = 150.f;
        float timeToTarget = 0.0001f;

        float targetRadius = 3.f;
        float slowRadius = 60.f;


        sf::Vector2f direction = targetData->getPosition() - spriteData->getPosition();
        float distance = vectorLength(direction);

        float targetSpeed = 0.f;

        if(distance < targetRadius){
            //stop
            output.linear = sf::Vector2f(0.0f, 0.0f);
            output.angular = 0.f;
            return output;
        }
        else if(distance > slowRadius){
            targetSpeed = maxSpeed;
        }   
        else{
            targetSpeed = (maxSpeed * distance) / slowRadius;
        }

        sf::Vector2f targetVelocity = direction;
        targetVelocity = normalizeVector(targetVelocity);
        targetVelocity *= targetSpeed;

        sf::Vector2f linear = targetVelocity - spriteData->getVelocity();
        linear = (linear/timeToTarget);

        if(vectorLength(linear) > maxAcceleration){
            linear = normalizeVector(linear);
            linear *= maxAcceleration;
        }

        float angular = 0.f;

        output = SteeringOutput(linear, angular);

        return output;
    }
};

