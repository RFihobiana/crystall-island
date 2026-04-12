#include "Game.hpp"
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/VideoMode.hpp>
Game::Game()
: m_window() {
    config_window();
}

void Game::config_window() {
    m_window.create(
        sf::VideoMode(1240, 940),
        "Crystall Island"
    );
}

void Game::run() {
    const float FPS = 60;
    sf::Clock clock;
    sf::Time time_since_last_update = sf::Time::Zero;
    sf::Time dt = sf::seconds(1.f / FPS);

    while(m_window.isOpen()) {
        for(
            time_since_last_update += clock.restart();
            time_since_last_update > dt;
            time_since_last_update -= dt
        ) {
            update(dt);
            handle_events();
        }

        handle_events();
        draw();
    }

}

void Game::handle_events() {
    sf::Event event;
    while(m_window.pollEvent(event)) {
        if(
            event.type == sf::Event::Closed
            || (
                event.type == sf::Event::KeyReleased
                && event.key.code == sf::Keyboard::Escape
            )
        ) m_window.close();
    }
}

void Game::update(sf::Time& dt) {}

void Game::draw(){
    m_window.clear();

    m_window.display();
}
