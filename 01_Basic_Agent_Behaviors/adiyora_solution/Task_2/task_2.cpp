#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
    sf::RenderWindow window(sf::VideoMode(640, 480), "Basic Agent Behaviors - Task 1");
    
    sf::Texture texture;
    if (!texture.loadFromFile("boid.png"))
    {
       std::cout << "Error loading the texture!" << std::endl;
    	return -1;
    }
    
    sf::Sprite sprite;
    sprite.setTexture(texture);
    sprite.setScale(150.f / texture.getSize().x, 100.f / texture.getSize().y);
	
    int frameCounter = 0;
    	
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        	
        window.clear(sf::Color::White);
        
        window.draw(sprite);
        
        if(frameCounter % 25 == 0)
        {
        	frameCounter = 0;

	        sprite.move(5.f, 0.f);

            sf::Vector2f position = sprite.getPosition();
            if(position.x >= 480){
                sprite.setPosition(0.f, 0.f);
            }
        }
        
        window.display();
        
        frameCounter += 1;
    }

    return 0;
}

