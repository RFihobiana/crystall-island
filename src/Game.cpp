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
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <tmxlite/Layer.hpp>
#include <tmxlite/ImageLayer.hpp>
#include <tmxlite/ObjectGroup.hpp>
#include <tmxlite/TileLayer.hpp>
#include <utility>

Game::Game()
: m_window()
, m_view()
, m_scroll_speed(sf::Vector2f(20.f, 0.f))
, m_map() {
    config_window();
    m_view = m_window.getDefaultView();

    if(!m_map.load("./assets/maps/level_1.tmx")) {
        throw std::runtime_error("Failed to load map");
    }

    load_textures();
    load_sprites();

    m_view.zoom(0.49f);
    m_view.setCenter(
        0.f,
        m_map.getTileCount().y * m_map.getTileSize().y * 0.50f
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
        texture->setSmooth(false);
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
        m_bg_textures.push_back(std::move(texture));
        
        sf::Sprite sprite(
            *m_bg_textures.back(),
            sf::IntRect(
                0, 
                0, 
                map_size.x, 
                m_bg_textures.back()->getSize().y));

        auto offset = image_layer.getOffset();
        sprite.setPosition(
            offset.x,
            offset.y
        );
        m_sprites.push_back(sprite);
    }

    else if(layer->getType() == tmx::Layer::Type::Tile) {
        const auto& tile_layer = layer->getLayerAs<tmx::TileLayer>();
        const auto& tiles = tile_layer.getTiles();
        const auto& tile_count = m_map.getTileCount();
        const auto tile_size = m_map.getTileSize();
        
        const auto& tilesets = m_map.getTilesets();
        if(tilesets.empty()) return;
        
        for(size_t y = 0; y < tile_count.y; y++) {
            for(size_t x = 0; x < tile_count.x; x++) {
                const size_t index = y * tile_count.x + x;  // FIX: y * width + x
                const auto& tile = tiles[index];           // FIX: use tiles[index]

                if(tile.ID == 0) continue;

                size_t corresponding_index = 0;
                for(size_t i = 0; i < tilesets.size(); i++) {
                    const auto& tileset = tilesets[i];
                    const auto first_gid = tileset.getFirstGID();
                    const auto last_gid = first_gid + tileset.getTileCount() - 1;

                    if(tile.ID >= first_gid && tile.ID <= last_gid) {
                        corresponding_index = i;
                        break;
                    }
                }

                const auto& tileset = tilesets[corresponding_index];
                const auto tile_info = tileset.getTile(tile.ID);
                
                sf::IntRect texture_rect(
                    tile_info->imagePosition.x,
                    tile_info->imagePosition.y,
                    tile_size.x,
                    tile_size.y
                );
                
                sf::Sprite sprite(*m_textures[corresponding_index], texture_rect);
                sprite.setPosition(
                    static_cast<float>(x * tile_size.x),
                    static_cast<float>(y * tile_size.y)
                );

                bool flipx = tile.flipFlags & tmx::TileLayer::FlipFlag::Horizontal;
                bool flipy = tile.flipFlags & tmx::TileLayer::FlipFlag::Vertical;
                
                if(flipx) sprite.setScale(-1.f, 1.f);
                if(flipy) sprite.setScale(1.f, -1.f);

                m_sprites.push_back(sprite);
            }
        }
    }
    
    else if (layer->getType() == tmx::Layer::Type::Object) {
        const auto& layer_object = layer->getLayerAs<tmx::ObjectGroup>();
        for(const auto& object: layer_object.getObjects()) {
            if(object.getName() == "spawn_player") {
                m_spawn_player.x = object.getPosition().x;
                m_spawn_player.y = object.getPosition().y;
            }
        }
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
