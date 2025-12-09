#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>

class Menu
{
public:
    Menu(float width, float height);
    void draw(sf::RenderWindow& window);
    void moveUp();
    void moveDown();
    int getSelectedItem() const { return selectedItemIndex; }

    const sf::Font& getFont() const { return font; } // Dodane dla GameState

private:
    int selectedItemIndex;
    sf::Font font;
    static const int MAX_LICZBA_POZIOMOW = 4;
    sf::Text menu[MAX_LICZBA_POZIOMOW];
    float menu_width;
    float menu_height;

    void initializeMenu();
};

#endif // MENU_H