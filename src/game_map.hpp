#ifndef GAME_MAP_HPP
#define GAME_MAP_HPP

#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <iostream>

class CreateBoard {
public:
    CreateBoard(int width, int height, sf::RenderWindow& window, std::string file_name);
    
    std::vector<sf::Sprite> get_blocks() const;
    void calc_block_size();
    void progress_window(const std::vector<std::vector<char>>& map);
    void read_of_file(std::ifstream& file);
    void open_file();
    bool is_position_valid(const sf::Vector2f& position) const;
    sf::Vector2f snap_to_grid(const sf::Vector2f& position) const;
    
    int get_rows() const { return rows; }
    int get_cols() const { return cols; }
    float get_block_size() const { return block_size; }
    int get_window_width() const { return window_width; }
    int get_window_height() const { return window_height; }
    const std::vector<std::vector<char>>& get_map() const { return map; }

private:
    int window_width;
    int window_height;
    sf::RenderWindow* game_window;
    std::string file_name_;
    std::vector<sf::Sprite> blocks;
    sf::Texture black_block_texture;
    sf::Texture green_block_texture;
    size_t rows = 0;
    size_t cols = 0;
    float block_size = 0;
    std::vector<std::vector<char>> map;
};

#endif