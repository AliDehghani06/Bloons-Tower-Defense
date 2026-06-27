#include <SFML/Graphics.hpp>
#include "ballon.hpp"
#include "game_map.hpp"
#include "player.hpp"
#include "render.hpp"
#include <iostream>
#include <vector>
#include <memory>

int main() {
    string file_name;
    getline(cin, file_name);

    sf::RenderWindow window(sf::VideoMode(1080, 720), "Balloon Game");
    window.setFramerateLimit(60);

    Player player(5, 350, 1);

    CreateBoard board(1080, 720, window, file_name);
    board.open_file();

    std::vector<std::vector<char>> map = board.get_map();
    if (map.empty()) {
        std::cerr << "Error: Map is empty!" << std::endl;
        return 1;
    }

    sf::Font font;
    if (!font.loadFromFile("assets/fonts/arial.ttf"))
    {
        std::cerr << "Error loading font!" << std::endl;
    }

    Render render(board, window, player, font);
    render.run();

    return 0;
}