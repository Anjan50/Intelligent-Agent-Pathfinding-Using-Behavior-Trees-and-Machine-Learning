#include <iostream>
#include "includes/KinematicData.h"
#include <SFML/Graphics.hpp>
#include "includes/SteeringOutput.h"
#include "includes/SteeringBehavior.h"
// #include "PositionMatching.cpp"
#include "Wander.cpp"
#include <deque>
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
    sf::RenderWindow window(sf::VideoMode(640.f, 480.f), "Steering Behaviors - Wander (Initial)");
    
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
	spriteTemp.setPosition(sf::Vector2f(100.f, 100.f));
    sf::FloatRect bounds = spriteTemp.getLocalBounds();
    spriteTemp.setOrigin(0.f / 2.0f, bounds.height / 2.0f);

    //initialize sprite data
    KinematicData spriteData(spriteTemp);
    spriteData.setPosition(spriteTemp.getPosition());
    spriteData.setVelocity(sf::Vector2f(0.f,0.f));
    spriteData.setOrientation(0.f); //degrees
    spriteData.setRotation(0.f); //degrees
    

    //Intialize Behavior Matching class
    PositionMatching positionMatching;
    OrientationMatching orientationMatching;
    Wander wander;
    
    //breadcrumbs
    deque <crumb> breadcrumbs;
    sf::Vector2f nextCrumbLocation = sf::Vector2f(0.f, 0.f);
    int crumbCount = 0;
    const int CRUMB_SIZE = 7;

    sf::Vector2f wanderPoint = spriteData.getPosition();
    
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
        
        float wanderOffset = 25.f;
        int wanderRadius = 20; //max change in orientation
        int wanderDistance = rand() % 50;

        if(  distance(spriteData.getPosition(), wanderPoint) <= wanderOffset )
        {

            float orientation = rand() % wanderRadius; //get the angel to change
            orientation = orientation * M_PI / 180.0; //radians
            
            float targetx = spriteData.getPosition().x + (wanderDistance);
            float targety = spriteData.getPosition().y + (wanderDistance);
            targetx = (targetx * cos(orientation) )+ (targety * sin(orientation));
            targety = (-targetx * cos(orientation) ) + (targety * sin(orientation));
            
            targetx = abs(fmod(targetx , 640.f));
            targety = abs(fmod(targety , 480.f));


            wanderPoint = sf::Vector2f( targetx, targety);

            cout<<"wander x : "<<wanderPoint.x<<"  y : "<<wanderPoint.y<<"\n";

        }

        KinematicData targetData;
        targetData.setOrientation(0.f);
        targetData.setPosition(wanderPoint);
        targetData.setVelocity(sf::Vector2f(0.f, 0.f));
        targetData.setRotation(0.f);

        SteeringOutput steeringOutput = wander.computeSteering(&spriteData, &targetData);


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



        for(auto x : breadcrumbs){
            x.draw(&window);
        }

        window.draw(spriteData.getSprite());
    
        window.display();
    }

    return 0;
}