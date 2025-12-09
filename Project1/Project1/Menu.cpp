#include "Menu.h"
#include <iostream>

Menu::Menu(float width, float height)
    : selectedItemIndex(0), menu_width(width), menu_height(height)
{
    if (!font.loadFromFile("arial.ttf"))
    {
        std::cerr << "Nie uda³o siê za³adowaæ czcionki arial.ttf\n";
    }
    initializeMenu();
}

void Menu::initializeMenu()
{
    std::string options[] = { "Nowa gra", "Wczytaj gre", "Wyniki", "Wyjscie" };
    float offset = 100.f;

    for (int i = 0; i < MAX_LICZBA_POZIOMOW; ++i)
    {
        menu[i].setFont(font);
        menu[i].setFillColor(sf::Color::White);
        menu[i].setString(options[i]);
        menu[i].setCharacterSize(48);

        sf::FloatRect textRect = menu[i].getLocalBounds();
        menu[i].setOrigin(textRect.left + textRect.width / 2.0f,
            textRect.top + textRect.height / 2.0f);

        menu[i].setPosition(sf::Vector2f(menu_width / 2.0f, menu_height / 2.0f + i * 80.f - offset));
    }
    menu[0].setFillColor(sf::Color::Red);
}

void Menu::draw(sf::RenderWindow& window)
{
    for (int i = 0; i < MAX_LICZBA_POZIOMOW; ++i)
    {
        window.draw(menu[i]);
    }
}

void Menu::moveUp()
{
    if (selectedItemIndex > 0)
    {
        menu[selectedItemIndex].setFillColor(sf::Color::White);
        selectedItemIndex--;
        menu[selectedItemIndex].setFillColor(sf::Color::Red);
    }
}

void Menu::moveDown()
{
    if (selectedItemIndex < MAX_LICZBA_POZIOMOW - 1)
    {
        menu[selectedItemIndex].setFillColor(sf::Color::White);
        selectedItemIndex++;
        menu[selectedItemIndex].setFillColor(sf::Color::Red);
    }
}