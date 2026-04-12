#include "Game.hpp"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <memory>
#include <stdexcept>
#include <tmxlite/Layer.hpp>
#include <tmxlite/ImageLayer.hpp>
#include <utility>

Game::Game()
: m_window()
, m_view()
, m_scroll_speed(sf::Vector2f(40.f, 0.f))
, m_map() {
    config_window();
    m_view = m_window.getDefaultView();

    if(!m_map.load("./assets/maps/level_1.tmx")) {
        throw std::runtime_error("Failed to load map");
    }

    load_textures();
    load_sprites();

    m_view.zoom(0.25f);
    m_view.setCenter(
        0.f,
        m_map.getTileCount().y * m_map.getTileSize().y * 0.25
    );
}

void Game::config_window() {
    m_window.create(
        sf::VideoMode(1200, 960),
        "Crystall Island"
    );
}

void Game::load_textures() {
    const auto& tilesets = m_map.getTilesets();
    for(const auto& tileset: tilesets) {
        std::unique_ptr<sf::Texture> texture(new sf::Texture());
        texture->loadFromFile(tileset.getImagePath());
        m_textures.push_back( std::move(texture));
    }
}

void Game::load_sprites() {
    const auto& layers = m_map.getLayers();

    for(const auto& layer: layers) {
        process_layer(layer);
    }

}

void Game::process_layer(const tmx::Layer::Ptr& layer) {
    if(layer->getType() == tmx::Layer::Type::Image) {
        auto& image_layer = layer->getLayerAs<tmx::ImageLayer>();
        const auto map_size = m_map.getTileSize() * m_map.getTileCount();
        
        std::unique_ptr<sf::Texture> texture(new sf::Texture());
        texture->loadFromFile(image_layer.getImagePath());
        texture->setRepeated(true);
        texture->setSmooth(false);
        m_textures.push_back(std::move(texture));

        sf::Sprite sprite(*m_textures[m_textures.size() - 1]);
        const auto texture_rect = sf::IntRect(
            0, 0,
            map_size.x,
            map_size.y / 2
        );
        sprite.setPosition(0, 0);
        
        sprite.setTextureRect(texture_rect);
        m_sprites.push_back(sprite);
    }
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

void Game::update(sf::Time& dt) {
    m_view.move(m_scroll_speed * dt.asSeconds());
}

void Game::draw(){
    m_window.clear();

    m_window.setView(m_view);
    for(const auto& sprite: m_sprites) 
        m_window.draw(sprite);

    m_window.display();
}
