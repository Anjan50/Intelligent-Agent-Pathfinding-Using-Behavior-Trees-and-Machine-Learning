#include <SFML/Graphics.hpp>
#include <bits/stdc++.h>
#include <SFML/Graphics/Transform.hpp>
using namespace std;


// Function to load texture present at "location"
bool loadTexture(sf::Texture *texture, string location)
{
    if (!texture->loadFromFile(location))
    {
        std::cout << "Error loading the texture!" << std::endl;
        return false;
    }
    return true;
}

// Function that creates sprite from texture and return sprite of desired scale
sf::Sprite createSprite(sf::Texture *texture, float scale)
{
    sf::Sprite sprite;
    sprite.setTexture(*texture);
    float width = sprite.getGlobalBounds().width;
    float height = sprite.getGlobalBounds().height;
    sprite.setScale((width * (1 + (scale / 100))) / texture->getSize().x, (height * (1 + (scale / 100))) / texture->getSize().y);

    return sprite;
}

int main()
{
    // Initializing the window of desired length
    sf::RenderWindow window(sf::VideoMode(640, 480), "Basic Agent Behaviors - Task 2");
    window.clear(sf::Color::White);

    // loading the sprite image in texture
    sf::Texture texture;
    if (!loadTexture(&texture, "boid.png"))
    {
        cout<<"Error loading the texture!\n";
        return -1;
    }

    // Initializing vector that will store the sprites
    vector<sf::Sprite> spritesArray;

    //variable to store how many times the sprite should be created
    int generateSpriteOnRight = 3;

    //variable to store when to generate sprite
    bool generateSprite = false;

    //variable to store the position of the sprite that is being iterated
    int counter = 0;

    //variable to store position of sprite in array to be deleted
    int toDelete = -1;

    //frame counter
    int frame = 0;

    while (window.isOpen())
    {
        // Only stop the loop when close button is clicked
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        //if array is empty initialize a new sprite
        if (spritesArray.empty())
        {
            cout << "empty array \n";

            generateSpriteOnRight = 3;

            // create a sprite for the top left corner where the start point is
            sf::Sprite sprite = createSprite(&texture, -85.f);
            sprite.setPosition(0.f, 0.f);
            sprite.setRotation(0.f);

            // add sprite to map
            spritesArray.push_back(sprite);

            cout << "width : " << sprite.getGlobalBounds().width << " height : " << sprite.getGlobalBounds().height << "\n";
        }

        if (frame % 20 == 0)
        {

            // to keep the int under memory
            frame = 0;

            counter = 0;

            for (auto it = spritesArray.begin(); it != spritesArray.end(); ++it)
            {

                sf::Sprite &sprite = *it;

                // move sprite
                float rotation = sprite.getRotation();
                if (rotation == 0.f)
                {
                    sprite.move(sf::Vector2f(10.f, 0.f));
                }
                else if (rotation == 90.f)
                {
                    sprite.move(sf::Vector2f(0.f, 6.803f));
                }
                else if (rotation == 180.f)
                {
                    sprite.move(sf::Vector2f(-10.f, 0.f));
                }
                else if (rotation == 270.f)
                {
                    sprite.move(sf::Vector2f(0.f, -6.803f));
                }
                else
                {
                    cout << "Rotation error : " << rotation << "\n";
                }

                sf::Vector2f position = sprite.getPosition();

                // reached right edge
                if (position.x + sprite.getGlobalBounds().width - sprite.getOrigin().x > window.getSize().x)
                {
                    // cout << "reached right edge  x : " << position.x << "  y : " << position.y << "\n";

                    sprite.setRotation(90.f);

                    sprite.setOrigin(sf::Vector2f(sprite.getGlobalBounds().width, 0.f));

                    float xstart = window.getSize().x;
                    sprite.setPosition(sf::Vector2f(xstart, 0.f));

                    if (generateSpriteOnRight > 0)
                    {
                        generateSpriteOnRight--;
                        generateSprite = true;
                    }
                }

                // reached bottom edge
                if (position.y + sprite.getGlobalBounds().height - sprite.getOrigin().y > window.getSize().y)
                {

                    // cout << "reached bottom edge  x : " << position.x << "  y : " << position.y << "\n";
                                    
                    sprite.setRotation(180.f);
                    float xstart = window.getSize().x ;
                    float ystart = window.getSize().y;
                    sprite.setPosition(sf::Vector2f(xstart, ystart-sprite.getGlobalBounds().height/6.803f));

                    sprite.setOrigin(sf::Vector2f(sprite.getGlobalBounds().width, sprite.getGlobalBounds().height));
                
                }

                // reached left edge
                if (position.x - sprite.getOrigin().x < 0)
                {
                    // cout << "reached left edge  x : " << position.x << "  y : " << position.y << "\n";

                    sprite.setRotation(270.f);
                    sprite.setPosition(sf::Vector2f(sprite.getGlobalBounds().height/6.803f, 480.f));

                    sprite.setOrigin(sf::Vector2f(0.f, sprite.getGlobalBounds().height));
                }

                // reached top edge
                if (position.y - sprite.getOrigin().y < 0)
                {
                    // cout << "reached top edge  x : " << position.x << "  y : " << position.y << "\n";

                    toDelete = counter;
                }

                counter++;

            } // for loop

        } // if frame

        frame++;

        if (generateSprite)
        {
            generateSprite = false;

            // ADD NEW SPRITE
            sf::Sprite spriteTL = createSprite(&texture, -85.f);

            spriteTL.setPosition(0.f, 0.f);
            spriteTL.setRotation(0.f);
            spriteTL.setOrigin(0.f, 0.f);

            // add sprite to map
            spritesArray.push_back(spriteTL);
        }

        if(toDelete != -1){
            spritesArray.erase(spritesArray.begin() + toDelete);
            toDelete = -1;
        }

        window.clear(sf::Color::White);

        //draw all sprites in the array
        for (auto it = spritesArray.begin(); it != spritesArray.end(); ++it)
        {
            sf::Sprite &sprite = *it;

            window.draw(sprite);
        }

        window.display();

    } // while window open

    return 0;

} // int main
