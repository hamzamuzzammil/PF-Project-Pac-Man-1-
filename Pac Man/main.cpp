#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
using namespace std; 

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 400, 300 }), "SFML Test");
    window.setFramerateLimit(60);

    sf::CircleShape circle(50.f);
    circle.setFillColor(sf::Color::Yellow);
    circle.setPosition({ 150.f, 100.f });

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear(sf::Color::Black);
        window.draw(circle);
        window.display();
    }
    cout << "Imran Khan" << endl;
    return 0;
}