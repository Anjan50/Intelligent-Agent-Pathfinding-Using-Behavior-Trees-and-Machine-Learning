#include <iostream>
#include "includes/KinematicData.h"
#include <SFML/Graphics.hpp>
#include "includes/SteeringOutput.h"
#include "includes/SteeringBehavior.h"
#include <cmath>


using namespace std;

class OrientationMatching : public SteeringBehavior {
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

    float mapToRange(float theta) {
        const float twoPi = 2 * M_PI;
        theta = fmod(theta, twoPi); // ensures angle is not greater than 360

        if (abs(theta) <= M_PI)
            return theta;
        else if (theta > M_PI)
            return theta - twoPi;
        else
            return theta + twoPi;
    }

    float mapToRangeDegrees(float theta) {
        theta = fmod(theta, 360.0f); // ensures angle is not greater than 360 degrees (-360, 360)

        if (abs(theta) <= 180.0f)
            return theta;
        else if (theta > 180.0f)
            return theta - 360.0f;
        else
            return theta + 360.0f;
    }

    float mod_360(float value)
    {
        float mul = 1.f;
        if(value < 0) mul = -1.f;

        float rv = mul*value;
        
        float v =  (fmod(rv, 360.f)) * mul;

        return v;
    }


    // virtual SteeringOutput computeSteering() const = 0;
    SteeringOutput computeSteering(KinematicData* spriteData, KinematicData* targetData) override{
        
        //logic for Velocity Matching
        SteeringOutput output;

        float maxAngularAcceleration = (450.0f); //degrees
        float maxRotation = (200.f); //angular velocity
        float timeToTarget = 0.00001f;

        float targetRadius = 1.f;
        float slowRadius = 50.f;

        sf::Vector2f direction = targetData->getPosition() - spriteData->getPosition();

        // float orientation = std::atan2(spriteData->getVelocity().y, spriteData->getVelocity().x); //angel between two points in radians
        float orientation = atan2(direction.y, direction.x);
        orientation = (orientation * 180.0f) / M_PI; //DEGREES

        orientation = mapToRangeDegrees(orientation);
        // cout<<"orien : "<<orientation<<"\n"; //target Rotation

        //angular velocity



        float rotation = orientation - spriteData->getOrientation(); //reqRotation1

        rotation = mapToRangeDegrees(rotation);
        // rotation = std::fmod(rotation + M_PI, 2 * M_PI) - M_PI;
        float reqRotation = rotation;
        
        float rotationSize = abs(reqRotation);

        float goalRotation = 0.f;

        //check if we are there
        if(rotationSize < targetRadius){
            output.linear = sf::Vector2f(0.0f, 0.0f);
            output.angular = 0.f;
            return output;
        }

        //if we are outside slowRadius, then use max rotation
        else if(rotationSize > slowRadius){
            goalRotation =  maxRotation;
        }

        //otherwise calculate a scaled rotation
        else{
            goalRotation = maxRotation * (rotationSize / slowRadius);
        }


        //the final goalRotation combines speed and direction
        //multiply by unit vector with direction kind of like normalize vector
        goalRotation *= rotation/rotationSize;

        //# Acceleration tries to get to the goal rotation.
        float angular = goalRotation - spriteData->getRotation();
        angular = (angular/timeToTarget);



        // check if acceleration is too much
        float angularAcceleration = abs(angular);
        if(angularAcceleration > maxAngularAcceleration){
            angular /= angularAcceleration;
            angular *= maxAngularAcceleration;
        }

        output.linear = sf::Vector2f(0.0f, 0.0f);
        output.angular = (angular);

        // cout<<"angular : "<< angular<<"\n";


        return output;
    }
};
