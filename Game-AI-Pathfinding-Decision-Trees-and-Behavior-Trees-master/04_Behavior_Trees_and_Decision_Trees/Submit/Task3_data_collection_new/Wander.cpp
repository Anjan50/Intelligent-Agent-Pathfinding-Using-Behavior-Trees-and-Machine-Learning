#include <iostream>
#include "includes/KinematicData.h"
#include <SFML/Graphics.hpp>
#include "includes/SteeringOutput.h"
#include "includes/SteeringBehavior.h"
#include "OrientationMatching.cpp"
#include "PositionMatching.cpp"
#include <cmath>


using namespace std;

class Wander  {

private:

    // Function to generate random binomial
    float randomBinomial() {
        return static_cast<float>(rand()) / static_cast<float>(RAND_MAX) - static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
    }

    

    float vectorLength(sf::Vector2f& v) {
        return sqrt((v.x * v.x) + (v.y * v.y));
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

public:
    sf::Vector2f asVector(float orientation) const {
        return sf::Vector2f(std::cos(orientation), std::sin(orientation));
    }

    OrientationMatching orientationMatching;
    PositionMatching positionMatching;

    SteeringOutput computeSteering(KinematicData* spriteData, KinematicData* targetData){
        
        //logic for Velocity Matching
        SteeringOutput output;

        // float angular = orientationMatching.computeSteering(spriteData, targetData).angular;
        sf::Vector2f linear = positionMatching.computeSteering(spriteData, targetData).linear;

        output.angular = 0.f; // angular;
        linear -= sf::Vector2f(10.f,10.f);
        output.linear = linear;
        

        return output;

    }

};
