#include <iostream>
#include "includes/KinematicData.h"
#include <SFML/Graphics.hpp>
#include "includes/SteeringOutput.h"
#include "includes/SteeringBehavior.h"
#include <cmath>


using namespace std;

class VelocityMatching : public SteeringBehavior {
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



    // virtual SteeringOutput computeSteering() const = 0;
    SteeringOutput computeSteering(KinematicData* spriteData, KinematicData* targetData) override{
        
        //logic for Velocity Matching
        SteeringOutput output;

        float timeToTarget = 0.0000001f;

        //calculating difference in velocity
        // float velocityDiffX = targetData->getVelocity().x - spriteData->getVelocity().x;
        // float velocityDiffY = targetData->getVelocity().y - spriteData->getVelocity().y;
        
        // sf::Vector2f linear((velocityDiffX/timeToTarget), (velocityDiffY/timeToTarget));

        sf::Vector2f linear = targetData->getVelocity() - spriteData->getVelocity();
        
        float maxAcceleration = 5000.f;
        if(vectorLength(linear) > maxAcceleration){
            linear = normalizeVector(linear);
            linear *= maxAcceleration;
        }

        float angular = targetData->getRotation() - spriteData->getRotation();

        output = SteeringOutput(linear, angular);

        return output;
    }
};

