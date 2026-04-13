#pragma once

#include <SFML/Graphics/View.hpp>
#include <SFML/System/Vector2.hpp>
#include <memory>
#include <tmxlite/Layer.hpp>
#include <tmxlite/Map.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Time.hpp>
#include <vector>

class Game {
    public:
        Game();
        void run();

    private:

        void config_window();
        void load_textures();
        void load_sprites();
        void process_layer(const tmx::Layer::Ptr& layer);

        void handle_events();
        void update(sf::Time& dt);
        void draw();

    private:
        sf::RenderWindow m_window;
        sf::View m_view;
        sf::Vector2f m_scroll_speed;

        tmx::Map m_map;
        std::vector<std::unique_ptr<sf::Texture>> m_textures;
        std::vector<std::unique_ptr<sf::Texture>> m_bg_textures;
        std::vector<sf::Sprite> m_sprites;

        sf::Vector2f m_spawn_player;
};
