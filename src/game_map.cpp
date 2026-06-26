#include "game_map.hpp"

CreateBoard::CreateBoard(int width, int height, sf::RenderWindow& window, std::string file_name) 
    : window_width(width), window_height(height), game_window(&window), file_name_(file_name) {}

std::vector<sf::Sprite> CreateBoard::get_blocks() const {
    return blocks;
}

void CreateBoard::calc_block_size() {
    float usable_width = window_width * 0.8f;
    float usable_height = window_height * 0.9f;
    if (cols == 0 || rows == 0) {
        std::cerr << "Error: Grid dimensions not set!" << std::endl;
        block_size = 0;
        return;
    }
    
    float block_width = usable_width / cols;
    float block_height = usable_height / rows;
    block_size = std::min(block_width, block_height);
    
}

void CreateBoard::progress_window(const std::vector<std::vector<char>>& map) {
    if (map.empty()) {
        std::cerr << "Error: Empty map provided!" << std::endl;
        return;
    }
    
    if (!black_block_texture.loadFromFile("assets/sprites/black_block1.png") || 
        !green_block_texture.loadFromFile("assets/sprites/green_block1.png")) {
        std::cerr << "Error: Failed to load textures!" << std::endl;
        return;
    }
    
    blocks.clear();
    
    float usable_width = window_width * 0.8f;
    float usable_height = window_height * 0.9f;
    
    float offsetX = 0;
    float offsetY = 720 / 10;
    
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            sf::Sprite block;
            block.setTexture(map[i][j] == '-' ? green_block_texture : black_block_texture);
            float scaleX = block_size / block.getTexture()->getSize().x;
            float scaleY = block_size / block.getTexture()->getSize().y;
            block.setScale(scaleX, scaleY);
            block.setPosition(offsetX + j * block_size, offsetY + i * block_size);
            blocks.push_back(block);
        }
    }
}

bool CreateBoard::is_position_valid(const sf::Vector2f& position) const {
    float usable_width = window_width * 0.8f;
    float usable_height = window_height * 0.9f;
    float offsetX = 0 + (usable_width - (cols * block_size)) / 2;
    float offsetY = window_height * 0.1f + (usable_height - (rows * block_size)) / 2;
    
    int col = static_cast<int>((position.x - offsetX) / block_size);
    int row = static_cast<int>((position.y - offsetY) / block_size);
    
    if (row >= 0 && row < static_cast<int>(rows) && col >= 0 && col < static_cast<int>(cols)) {
        return map[row][col] == '-';
    }
    return false;
}

sf::Vector2f CreateBoard::snap_to_grid(const sf::Vector2f& position) const {
    float usable_width = window_width * 0.8f;
    float usable_height = window_height * 0.9f;
    float offsetX = 0 + (usable_width - (cols * block_size)) / 2;
    float offsetY = window_height * 0.1f + (usable_height - (rows * block_size)) / 2;
    
    int col = static_cast<int>((position.x - offsetX) / block_size);
    int row = static_cast<int>((position.y - offsetY) / block_size);
    
    return sf::Vector2f(
        offsetX + col * block_size + block_size / 2,
        offsetY + row * block_size + block_size / 2
    );
}

void CreateBoard::read_of_file(std::ifstream& file) {
    std::string line;
    rows = 0;
    cols = 0;
    while (std::getline(file, line)) {
        if (line.size() > cols) cols = line.size();
        rows++;
    }
    file.clear();
    file.seekg(0);
    map.resize(rows, std::vector<char>(cols, ' '));
    for (size_t i = 0; i < rows; i++) {
        if (!std::getline(file, line)) break;
        for (size_t j = 0; j < line.size(); j++) {
            map[i][j] = line[j];
        }
    }
    calc_block_size();
    progress_window(map);
}

void CreateBoard::open_file() {
    std::ifstream file(file_name_);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open map file!" << std::endl;
        return;
    }
    read_of_file(file);
}