#ifndef BUTTON_HPP
#define BUTTON_HPP
#pragma once

#include <SFML/Graphics.hpp>
#include <memory>

class Button {
public:
    Button(sf::Vector2f position, sf::Vector2f size, const std::string& type, sf::Font& font);
    std::string load_pictures(const std::string& type);
    void sprite_picture(sf::Vector2f position);
    void draw(sf::RenderWindow& window, bool enough_money) const;
    bool contains(sf::Vector2f point) const;

private:
    sf::RectangleShape shape;
    sf::Text label;
    sf::RectangleShape towerShape;
    sf::RectangleShape towerShapeBlack;
    std::shared_ptr<sf::Texture> towerTexture;
    std::shared_ptr<sf::Texture> towerTextureBlack;
};

#endif
