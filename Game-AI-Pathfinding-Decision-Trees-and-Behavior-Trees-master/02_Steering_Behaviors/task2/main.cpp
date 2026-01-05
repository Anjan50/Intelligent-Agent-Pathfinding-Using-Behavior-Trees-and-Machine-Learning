#include <iostream>
#include "includes/KinematicData.h"
#include <SFML/Graphics.hpp>
#include "includes/SteeringOutput.h"
#include "includes/SteeringBehavior.h"
#include "PositionMatching.cpp"
#include "OrientationMatching.cpp"
#include<deque>
#include <cmath>

using namespace std;


float distance(sf::Vector2f p1, sf::Vector2f p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

class crumb : sf::CircleShape
{
    public:

        crumb()
        {
            this->setRadius(10.f);
            srand(time(NULL));
            this->setFillColor(sf::Color(0, 0, 255, 255));
            this->setPosition(-100, -100);
        }

        //tell breadcrumb to render self, using current render window
        void draw(sf::RenderWindow* window)
        {
            window->draw(*this);
        }

        //set position of breadcrumb
        void drop(float x, float y)
        {
            this->setPosition(x, y);
        }

        //set position of breadcrumb
        void drop(sf::Vector2f position)
        {
            this->setPosition(position);
        }

        sf::Vector2f get()
        {
            return this->getPosition();
        }
};


int main()
{
    sf::RenderWindow window(sf::VideoMode(800.f, 800.f), "Steering Behaviors - Orientation & Position Matching");
    
    //load texture
    sf::Texture texture;
    if (!texture.loadFromFile("boid.png", sf::IntRect(0, 0, 930, 627)))
    {
       std::cout << "Error loading the texture!" << std::endl;
    	return -1;
    }
    
    //load sprite
    sf::Sprite spriteTemp;
    spriteTemp.setTexture(texture);
    spriteTemp.scale(0.04,0.04);
	spriteTemp.setPosition(sf::Vector2f(500.f, 500.f));
    sf::FloatRect bounds = spriteTemp.getLocalBounds();
    spriteTemp.setOrigin(0.f / 2.0f, bounds.height / 2.0f);

    //initialize sprite data
    KinematicData spriteData(spriteTemp);
    spriteData.setPosition(spriteTemp.getPosition());
    spriteData.setVelocity(sf::Vector2f(0.f,0.f));
    spriteData.setOrientation(0.f); //degrees
    spriteData.setRotation(0.f); //degrees
    

    KinematicData mouseData;
    mouseData.setOrientation(0.f); 
    mouseData.setRotation(0.f);
    
    //Intialize Behavior Matching class
    PositionMatching positionMatching;
    OrientationMatching orientationMatching;

    bool mouseClicked = false;

    //breadcrumbs
    deque <crumb> breadcrumbs;
    sf::Vector2f nextCrumbLocation = sf::Vector2f(0.f, 0.f);
    int crumbCount = 0;
    const int CRUMB_SIZE = 7;
    
    sf::Clock deltaClock;
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2f mousePosition = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
                    mouseData.setPosition(mousePosition);
                    mouseClicked = true;
                    deltaClock.restart();
                }
            }
        }

        	
        window.clear(sf::Color::White);
        
        
        
        if(mouseClicked){

            cout<<"Mouse Clicked\n";

            // Get acceleration linear and angular
            SteeringOutput linearOutput = positionMatching.computeSteering(&spriteData, &mouseData);
            SteeringOutput angularOutput = orientationMatching.computeSteering(&spriteData, &mouseData);
            
            //linearOutput.getLinear()
            if( linearOutput.getLinear() == sf::Vector2f(0.0f, 0.0f) && angularOutput.getAngular() == 0.f ){
                mouseClicked = false;
                // spriteData.setRotation(0.f);
                continue;
            }

            SteeringOutput steeringOutput;
            steeringOutput.linear = linearOutput.getLinear();//sf::Vector2f(0.0f, 0.0f);//linearOutput.getLinear();
            steeringOutput.angular = angularOutput.getAngular();


            //calculate the time elapsed since last frame
            sf::Time deltaTimeClock = deltaClock.restart();
            float deltaTime = deltaTimeClock.asSeconds();

            //update sprite velocity and angular rotation to match target(mouse) using steering output
            spriteData.updateSpriteBySteeringOutput(steeringOutput,deltaTime);

            //update sprite postion and orientation
            spriteData.updateSpritePositionOrientation(deltaTime);


            // Breadcrumb logic
          
            if( sqrt( pow(spriteData.getPosition().x - nextCrumbLocation.x, 2.0) + pow(spriteData.getPosition().y - nextCrumbLocation.y, 2.0 ))  > 25 ) 
            {
                crumb c;
                c.drop(nextCrumbLocation); 
                nextCrumbLocation = spriteData.getPosition();

                if (crumbCount > CRUMB_SIZE){
                     breadcrumbs.pop_front(); 
                     breadcrumbs.push_back(c); 
                }
                else{
                    breadcrumbs.push_back(c);
                }

                crumbCount++;
            }

        }//if clicked


        for(auto x : breadcrumbs){
            x.draw(&window);
        }

        window.draw(spriteData.getSprite());
    
        window.display();
    }

    return 0;
}


