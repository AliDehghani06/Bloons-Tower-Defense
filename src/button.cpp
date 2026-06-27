#include "button.hpp"
#include <iostream>

Button::Button(sf::Vector2f position, sf::Vector2f size, const std::string& type, sf::Font& font)
    : label(),
      towerShape(),
      towerShapeBlack(),
      towerTexture(std::make_shared<sf::Texture>()),
      towerTextureBlack(std::make_shared<sf::Texture>())
{
    std::string price_text = load_pictures(type);

    sprite_picture(position);

    shape.setSize(size);
    shape.setPosition(position);
    shape.setFillColor(sf::Color::Transparent);
}

std::string Button::load_pictures(const std::string& type){
    std::string price_text;
    if (type == "NORMAL") {
        towerTexture->loadFromFile("assets/sprites/normal_icon.jpg");
        towerTextureBlack->loadFromFile("assets/sprites/normal_icon1.jpg");
        price_text = "250";
    } else if (type == "ICE") {
        towerTexture->loadFromFile("assets/sprites/ice_icon.jpg");
        towerTextureBlack->loadFromFile("assets/sprites/ice_icon1.jpg");
        price_text = "350";
    } else if (type == "BOMB") {
        towerTexture->loadFromFile("assets/sprites/bomb_icon.jpg");
        towerTextureBlack->loadFromFile("assets/sprites/bomb_icon1.jpg");
        price_text = "800";
    }
    return price_text;
}

void Button::sprite_picture(sf::Vector2f position){
    if (towerTexture->getSize().x > 0) {
        towerShape.setTexture(towerTexture.get());
        towerShape.setSize({180.f, 150.f});
        towerShape.setPosition(position);
    }

    if (towerTextureBlack->getSize().x > 0) {
        towerShapeBlack.setTexture(towerTextureBlack.get());
        towerShapeBlack.setSize({180.f, 150.f});
        towerShapeBlack.setPosition(position);
    }
}

void Button::draw(sf::RenderWindow& window, bool enough_money) const {
    if (enough_money)
        window.draw(towerShape);
    else
        window.draw(towerShapeBlack);
}

bool Button::contains(sf::Vector2f point) const {
    return shape.getGlobalBounds().contains(point);
}
