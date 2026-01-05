#include <iostream>
#include "includes/KinematicData.h"
#include <SFML/Graphics.hpp>
#include "includes/SteeringOutput.h"
#include "includes/SteeringBehavior.h"
#include "VelocityMatching.cpp"
#include <cmath>

using namespace std;


float distance(sf::Vector2f p1, sf::Vector2f p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(2000.f, 1800.f), "Steering Behaviors - Velocity Matching");
    
    //load texture
    sf::Texture texture;
    if (!texture.loadFromFile("boid.png"))
    {
       std::cout << "Error loading the texture!" << std::endl;
    	return -1;
    }
    
    //load sprite
    sf::Sprite spriteTemp;
    spriteTemp.setTexture(texture);
    spriteTemp.setScale(150.f / texture.getSize().x, 100.f / texture.getSize().y);
	spriteTemp.setPosition(sf::Vector2f(100.f, 100.f));

    //initialize sprite data
    KinematicData spriteData(spriteTemp);
    spriteData.setPosition(spriteTemp.getPosition());
    spriteData.setVelocity(sf::Vector2f(0.f,0.f));
    spriteData.setOrientation(0.f); //degrees
    spriteData.setRotation(0.f); //degrees

    int frameCounter = 0;

    //getting mouse position
    sf::Clock clock;
    KinematicData mouseData;
    sf::Vector2f prevMousePos = sf::Vector2f(sf::Mouse::getPosition(window));
    sf::Vector2f currentMousePos = prevMousePos;

    mouseData.setPosition(currentMousePos);

    spriteData.setPosition(currentMousePos);

    //Intialize velcityMatching class
    VelocityMatching matchVelocity;

    sf::Clock deltaClock;
    	
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        	
        window.clear(sf::Color::White);
        
        window.draw(spriteData.getSprite());
        
        // if(frameCounter % 10 == 0)
        // {

            //logic here

        	frameCounter = 0;
        

            currentMousePos = sf::Vector2f(sf::Mouse::getPosition(window));
            mouseData.setPosition(currentMousePos);
             
            sf::Time mouseClockTime = clock.restart();
            float mouseSeconds = mouseClockTime.asSeconds();

            //calculating mouse velocity
            float mouseDist = distance(prevMousePos, currentMousePos);
            float mouseVelocityX = (currentMousePos.x - prevMousePos.x) / mouseSeconds;
            float mouseVelocityY = (currentMousePos.y - prevMousePos.y) / mouseSeconds;

            prevMousePos = currentMousePos;

            //updating mouse velocity and multiplying it with 100 to make the velocity's unit similar to speed of mouse
            mouseData.setVelocity(sf::Vector2f(mouseVelocityX, mouseVelocityY));
            

            // Get difference in linear velocity and angular velocity of target(mouse) and character(sprite)
            SteeringOutput steeringOutput = matchVelocity.computeSteering(&spriteData, &mouseData);
           

            sf::Time deltaClockTime = deltaClock.restart();
            float deltaTime = deltaClockTime.asSeconds();

            //update sprite velocity and angular rotation to match target(mouse) using steering output
            spriteData.updateSpriteBySteeringOutput(steeringOutput, deltaTime);

            //update sprite postion and orientation
            spriteData.updateSpritePositionOrientation(deltaTime);

            //draw sprite
            // window.draw(spriteData.getSprite());

        // }
        // window.draw(sprite);

        cout<<"mouse prev x : "<<prevMousePos.x<<" y : "<<prevMousePos.y<<"\n";
        cout<<"mouse curr x : "<<currentMousePos.x<<" y : "<<currentMousePos.y<<"\n";
        cout<<"SpriteData getSprite x : "<<spriteData.getSprite().getPosition().x<<" y : "<<spriteData.getSprite().getPosition().y<<"\n";
        cout<<"SpriteData getPosition x : "<<spriteData.getPosition().x<<" y : "<<spriteData.getPosition().y<<"\n\n\n";

        window.display();
        
        frameCounter += 1;
    }

    return 0;
}


