#include <SFML/Graphics.hpp>
#include <iostream>

#include "Game.h"
#include "Menu.h"
#include "GameState.h"

enum class GameStateEnum { Menu, Playing, Scores, GameOver, Exiting };

const int APP_WIDTH = 800;
const int APP_HEIGHT = 600;

int main()
{
    sf::RenderWindow window(sf::VideoMode({ APP_WIDTH, APP_HEIGHT }), "GRA WOJCIECHA");
    sf::Clock deltaClock;

    Menu menu(window.getSize().x, window.getSize().y);
    Game game;

    GameStateEnum currentState = GameStateEnum::Menu;

    window.setFramerateLimit(60);

    // Obiekt do wyświetlania tekstu w stanie GameOver
    sf::Text gameOverText;
    gameOverText.setFont(menu.getFont());
    gameOverText.setString("KONIEC GRY! \n\nNaciśnij ENTER, by wrócić do MENU.");
    gameOverText.setCharacterSize(50);
    gameOverText.setFillColor(sf::Color::Red);
    sf::FloatRect textRect = gameOverText.getLocalBounds();
    gameOverText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    gameOverText.setPosition(sf::Vector2f(APP_WIDTH / 2.0f, APP_HEIGHT / 2.0f));


    while (window.isOpen())
    {
        sf::Time dt = deltaClock.restart();
        sf::Event event;

        // --- OBSŁUGA ZDARZEŃ ---
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed) {
                if (currentState == GameStateEnum::Menu)
                {
                    if (event.key.code == sf::Keyboard::Up) menu.moveUp();
                    if (event.key.code == sf::Keyboard::Down) menu.moveDown();

                    if (event.key.code == sf::Keyboard::Enter)
                    {
                        int selectedItem = menu.getSelectedItem();
                        if (selectedItem == 0) { // Nowa gra
                            currentState = GameStateEnum::Playing;
                            game.resetGame();
                        }
                        else if (selectedItem == 1) { // Wczytaj grę
                            GameState loadedState;
                            if (loadedState.loadFromFile("zapis.txt")) {
                                loadedState.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                                currentState = GameStateEnum::Playing;
                                std::cout << "Gra wczytana pomyślnie!\n";
                            }
                            else {
                                std::cerr << "BŁĄD: Nie można wczytać pliku zapisu (zapis.txt).\n";
                            }
                        }
                        else if (selectedItem == 3) { // Wyjście
                            currentState = GameStateEnum::Exiting;
                            window.close();
                        }
                    }
                }
                else if (currentState == GameStateEnum::Playing)
                {
                    // Zapis stanu gry (F5)
                    if (event.key.code == sf::Keyboard::F5) {
                        GameState snapshot;
                        snapshot.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                        if (snapshot.saveToFile("zapis.txt")) {
                            std::cout << "Gra zapisana pomyślnie!\n";
                        }
                    }
                    if (event.key.code == sf::Keyboard::Escape) {
                        currentState = GameStateEnum::Menu;
                    }
                }
                else if (currentState == GameStateEnum::GameOver)
                {
                    if (event.key.code == sf::Keyboard::Enter) {
                        currentState = GameStateEnum::Menu;
                    }
                }
            }
        }

        // --- LOGIKA AKTUALIZACJI (update) ---
        if (currentState == GameStateEnum::Playing)
        {
            // Płynny ruch paletki (sprawdzanie stanu klawisza, nie zdarzenia)
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
                game.getPaletka().przesunLewo();
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
                game.getPaletka().przesunPrawo();
            }

            game.update(dt);

            // Sprawdzenie warunku przegranej
            if (game.checkGameOver()) {
                currentState = GameStateEnum::GameOver;
                std::cout << "--- PRZEGRANA! --- \n";
            }
        }

        // --- RENDEROWANIE ---
        window.clear();

        if (currentState == GameStateEnum::Menu)
        {
            menu.draw(window);
        }
        else if (currentState == GameStateEnum::Playing)
        {
            game.render(window);
        }
        else if (currentState == GameStateEnum::GameOver)
        {
            game.render(window);
            window.draw(gameOverText);
        }

        window.display();
    }

    return 0;
}