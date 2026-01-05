#include <iostream>
#include "includes/KinematicData.h"
#include <SFML/Graphics.hpp>
#include "includes/SteeringOutput.h"
#include "includes/SteeringBehavior.h"
#include <ctime> 
#include <deque>
#include <cmath>


using namespace std;


float window_width = 640.f;
float window_height = 480.f;

float distance(sf::Vector2f p1, sf::Vector2f p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}



class crumb 
{
    public:

        sf::CircleShape c;
        float radius = 2.5f;

        crumb()
        {
            c.setRadius(radius);
            srand(time(NULL));
            c.setFillColor(sf::Color(0, 0, 255, 255));
            c.setPosition(-100, -100);
        }

        //set position of breadcrumb
        void drop(float x, float y)
        {
            c.setPosition(x, y);
        }
};




class Boid
{
    public:
        sf::CircleShape boid;
        float radius;

        sf::Vector2f velocity;
        sf::Vector2f acceleration;

        Boid(const sf::Vector2f& init_pos, const sf::Vector2f init_vel)
        :velocity(init_vel)
        {
            radius = 5;
            boid.setPosition(init_pos);
            boid.setRadius(radius);
            boid.setOrigin(radius, radius);
            boid.setFillColor(sf::Color(255, 0, 0));
        }

        void addAcceleration(const sf::Vector2f& acceleration)
        {
            this->acceleration += acceleration;
            velocity += acceleration;
        }

        void move()
        {   
            boid.move(velocity);
        }

};

class Flock{
    public:
        std::vector<Boid> boids;
        sf::RenderWindow* window = nullptr;

        float maxVelocity = 60.f;

        float alignmentMul = 1.8f;
        float cohesionMul = 0.85f;
        float separationMul = 1.25f;

        float alignmentRadius = 95.f;
        float separationRadius = 40.f;
        float cohesionRadius = 100.f;

        int numberOfBoids = 8;


        // typedef deque<crumb> DequeOfCrumb;
        // typedef vector<DequeOfCrumb> breadcrumbs;
        // VectorOfDequeOfCrumb breadcrumbs();

        vector<deque<crumb>> breadcrumbs;
        vector<sf::Vector2f> nextCrumbLocations;
        // sf::Vector2f nextCrumbLocation = sf::Vector2f(0.f, 0.f);
        int crumbCount = 0;
        const int CRUMB_SIZE = 4;

        Flock(sf::RenderWindow* win)
        :window(win)
        {
            
            for (int i = 0; i < numberOfBoids; i++){
                add();
                deque<crumb> crumbsDeque;
                breadcrumbs.push_back(crumbsDeque);

                sf::Vector2f defaultLocation = sf::Vector2f(0.f, 0.f);
                nextCrumbLocations.push_back(defaultLocation);
            }
        }

        void add()
        {
            Boid b( sf::Vector2f{ float(rand() % 100) + 25, float(rand() % 100) + 25 }, sf::Vector2f{ float(rand()%2), float(rand()%3) } );
            boids.push_back(b);
        }
        
        void checkBoundaries(Boid& boid)
        {
            // Reset position of a boid if it's outside the window
            if (boid.boid.getPosition().x > static_cast<float>(window_width ))
            {
                boid.boid.setPosition(0.f, boid.boid.getPosition().y);
            }
            else if (boid.boid.getPosition().x < 0.f)
            {
                boid.boid.setPosition(static_cast<float>(window_width), boid.boid.getPosition().y);
            }

            if (boid.boid.getPosition().y > static_cast<float>(window_height))
            {
                boid.boid.setPosition(boid.boid.getPosition().x, 0.f);
            }
            else if (boid.boid.getPosition().y < 0.f)
            {
                boid.boid.setPosition(boid.boid.getPosition().x, static_cast<float>(window_height));
            }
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

        float vectorLength(sf::Vector2f& v) {
            return sqrt((v.x * v.x) + (v.y * v.y));
        }

        float vectorDistance(sf::Vector2f p1, sf::Vector2f p2) {
            return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
        }

        sf::Vector2f alignment(const Boid& targetBoid)
        {

            sf::Vector2f result = sf::Vector2f(0.f, 0.f);
            int neighbors = 0;

            for (const Boid& boid : boids)
            {
                float dist = vectorDistance(boid.boid.getPosition(), targetBoid.boid.getPosition());
                
                if (&boid != &targetBoid && dist < alignmentRadius)
                {
                    result += boid.velocity;
                    neighbors++;
                }
            }

            if (neighbors == 0)
            {
                return sf::Vector2f(0.f, 0.f);
            }

            // Direction vector to nearby boids
            result /= static_cast<float>(neighbors);
            result = normalizeVector(result);    

            return result;
        }

        sf::Vector2f separation(const Boid& targetBoid)
        {
            sf::Vector2f result = sf::Vector2f(0.f, 0.f);
            int neighbors = 0;

            for (const auto& boid : boids)
            {
                float dist = vectorDistance(boid.boid.getPosition(), targetBoid.boid.getPosition());
                if (&boid != &targetBoid && dist < separationRadius)
                {
                    result -= boid.boid.getPosition() - targetBoid.boid.getPosition();
                    neighbors++;
                }
            }

            if(neighbors == 0){
                return sf::Vector2f(0.f, 0.f);
            }

            result = normalizeVector(result);
            return result;
        }

        sf::Vector2f cohesion(const Boid& targetBoid)
        {
            sf::Vector2f result = sf::Vector2f(0.f, 0.f);
            int neighbors = 0;

            for (const auto& boid : boids)
            {
                float dist = vectorDistance(boid.boid.getPosition(), targetBoid.boid.getPosition());
                
                if (&boid != &targetBoid && dist > 0 && dist < cohesionRadius)
                {
                    result += boid.boid.getPosition();
                    neighbors++;
                }
            }

            if (neighbors == 0)
            {
                return sf::Vector2f(0.f, 0.f);
            }

            // Direction vector towards the center of mass
            result /= static_cast<float>(neighbors);
            result -= targetBoid.boid.getPosition();
            result = normalizeVector(result);

            return result;
        }

        void Display()
        {
            for (const Boid& boid : boids){
                window->draw(boid.boid);
            }

            for(auto curr : breadcrumbs){
                for(auto crumb : curr){
                    window->draw(crumb.c);
                }
            }

            window->display();
        }

        void update(float deltaTime)
        {
            int counter = 0;
            for (auto& boid : boids)
            {			
                checkBoundaries(boid);
                boid.velocity += (alignmentMul * alignment(boid) + cohesionMul * cohesion(boid) + separationMul * separation(boid) );
                boid.velocity = normalizeVector(boid.velocity) * maxVelocity;
                boid.boid.setPosition(boid.boid.getPosition() + (boid.velocity * deltaTime));
                
                deque<crumb> currentBreadCrumbs = breadcrumbs.at(counter);
                sf::Vector2f lastLocation = nextCrumbLocations.at(counter);
                
                if( sqrt( pow(boid.boid.getPosition().x - lastLocation.x, 2.0) + pow(boid.boid.getPosition().y - lastLocation.y, 2.0 ))  > 16 ) 
                {
                    crumb c = crumb();
                    c.drop(lastLocation.x, lastLocation.y); 
                    lastLocation = boid.boid.getPosition();

                    if (currentBreadCrumbs.size() >= CRUMB_SIZE){
                            currentBreadCrumbs.pop_front(); 
                            currentBreadCrumbs.push_back(c); 
                    }
                    else{
                        currentBreadCrumbs.push_back(c);
                    }
                }

                breadcrumbs.at(counter) = currentBreadCrumbs; 
                nextCrumbLocations.at(counter) = lastLocation;
                counter++;
            }

            Display();
        }
};

//breadcrumbs



int main()
{
    sf::RenderWindow window(sf::VideoMode(window_width, window_height), "Steering Behaviors - Flocking");

    sf::Clock deltaClock;


    Flock flock(&window);
    while (window.isOpen())
    {

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        
        window.clear(sf::Color::White);

        //calculate the time elapsed since last frame
        sf::Time deltaTimeClock = deltaClock.restart();
        float deltaTime = deltaTimeClock.asSeconds();

        flock.update(deltaTime);    


    }

    return 0;
}