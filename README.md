<p align="center">
  <img src="docs/banner.png" alt="Bloons Tower Defense Banner">
</p>
# 🎈 Bloons Tower Defense

<p align="center">

A **Tower Defense** game inspired by the classic **Bloons Tower Defense**, developed in **Modern C++ (C++20)** using the **SFML** multimedia library.

Designed with object-oriented programming principles, configurable game maps, customizable enemy waves, and an extensible architecture.

</p>

---

<p align="center">

![Language](https://img.shields.io/badge/C%2B%2B-20-blue.svg)
![SFML](https://img.shields.io/badge/SFML-3.1-green)
![Platform](https://img.shields.io/badge/Platform-Linux-orange)
![Build](https://img.shields.io/badge/Build-Make%20%7C%20CMake-success)
![License](https://img.shields.io/badge/License-MIT-yellow)

</p>

---

## 📖 About The Project

This project is a desktop implementation of a **Tower Defense** game inspired by the famous **Bloons Tower Defense** series.

The objective is to strategically place different types of defensive towers in order to stop incoming waves of balloons before they reach the end of the path.

Unlike a hardcoded implementation, both the **game map** and **enemy wave configurations** are designed to be customizable, making it easy to create new levels without modifying the game logic.

This project was primarily developed to strengthen object-oriented programming skills while also focusing on clean architecture, modularity, and game development using **SFML**.

---

## ✨ Features

### 🎮 Gameplay

* Real-time Tower Defense gameplay
* Multiple enemy waves
* Health Point (HP) system
* In-game economy (Money System)
* Pause / Resume support
* Win and Lose screens
* Background music
* Sound effects
* Collision detection
* Smooth animations

---

### 🏰 Towers

The player can choose between three different tower types:

| Tower           | Ability                           |
| --------------- | --------------------------------- |
| 🟢 Normal Tower | Shoots the nearest balloon        |
| ❄️ Ice Tower    | Freezes balloons temporarily      |
| 💣 Bomb Tower   | Deals area-of-effect (AoE) damage |

---

### 🎈 Balloons

Two balloon types are currently implemented:

| Balloon          | Behavior                                                  |
| ---------------- | --------------------------------------------------------- |
| Normal Balloon   | Standard enemy                                            |
| Pregnant Balloon | Splits into **two Normal Balloons** after being destroyed |

---

### 🗺️ Custom Maps

The game map is **not hardcoded**.

Instead, it is loaded from an external text file.

This allows creating completely different game levels without recompiling the project.

---

### 🌊 Configurable Waves

Enemy waves are configurable through the source configuration, making it easy to adjust:

* Balloon types
* Spawn order
* Wave difficulty
* Number of enemies

---

## 🛠 Technologies

* C++20
* SFML 3.1
* GNU Make
* CMake
* Git
* GitHub

---

## 🧩 Object-Oriented Design

This project extensively uses object-oriented programming concepts.

### ✔ Encapsulation

Game objects manage and protect their internal state through well-defined interfaces.

### ✔ Inheritance

Different tower and balloon types inherit from common base classes.

### ✔ Polymorphism

Virtual functions allow different balloon and tower behaviors while sharing a common interface.

### ✔ Composition

Major game systems are composed of multiple independent classes such as:

* Render
* Player
* Tower
* Balloon
* GameMap
* WaveManager

---

## 📷 Screenshots

<p align="center">
  <img src="docs/screenshots/start-menu.png" width="48%">
  <img src="docs/screenshots/gameplay.png" width="48%">
</p>

<p align="center">
  <img src="docs/screenshots/win-screen.png" width="48%">
  <img src="docs/screenshots/lose-screen.png" width="48%">
</p>

## 🎥 Gameplay Demo

<video src="docs/gameplay.webm" controls width="900"></video>

# 🚀 Getting Started

Follow the steps below to build and run the project on your machine.

---

# 📋 Prerequisites

Before building the project, make sure the following tools are installed:

| Software     | Version                                  |
| ------------ | ---------------------------------------- |
| C++ Compiler | C++20 compatible                         |
| GNU Make     | Latest                                   |
| CMake        | 3.20 or newer (optional but recommended) |
| SFML         | 3.1                                      |

Example packages on Ubuntu:

```bash
sudo apt install g++ make cmake libsfml-dev
```

Verify your compiler:

```bash
g++ --version
```

Verify SFML:

```bash
pkg-config --modversion sfml-all
```

---

# 📥 Clone Repository

```bash
git clone https://github.com/<your-username>/Bloons-Tower-Defense.git

cd Bloons-Tower-Defense
```

---

# ⚙️ Build Using Make

Compile the project:

```bash
make
```

This generates the executable:

```text
program
```

---

# ⚙️ Build Using CMake

Although the project includes a Makefile, CMake support is also provided for cross-platform development.

```bash
mkdir build

cd build

cmake ..

make
```

or

```bash
cmake -B build

cmake --build build
```

---

# ▶ Running the Game

Execute:

```bash
./program
```

The program expects the map file name as standard input.

Example:

```text
./program

map.txt
```

The game will then load the specified map and start.

---

# 🗺 Creating Your Own Maps

One of the main goals of this project is to separate game logic from game data.

Instead of hardcoding the map, the game loads it from an external text file.

This makes it possible to create completely different levels without recompiling the project.

Simply create another map file and provide its filename when starting the game.

---

# 🌊 Wave Configuration

Enemy waves are defined separately from the rendering and gameplay logic.

By editing the wave configuration source, you can customize:

* Number of waves
* Enemy order
* Balloon types
* Spawn timing
* Overall game difficulty

This design keeps the gameplay logic independent from game balancing.

---

# 📁 Project Structure

```text
Bloons-Tower-Defense
│
├── assets/
│   ├── fonts/
│   ├── sounds/
│   └── sprites/
│
├── docs/
│   ├── screenshots/
│   └── gameplay.gif
│
├── src/
│   ├── main.cpp
│   ├── render.*
│   ├── tower.*
│   ├── ballon.*
│   ├── balloon_wave_manager.*
│   ├── game_map.*
│   ├── player.*
│   └── ...
│
├── .github/
│
├── Makefile
├── CMakeLists.txt
├── map.txt
├── README.md
└── LICENSE
```

---

# 🏛 Project Architecture

The project follows a modular object-oriented architecture.

```
                 +----------------+
                 |     main()     |
                 +-------+--------+
                         |
                         v
                 +---------------+
                 |    Render     |
                 +-------+-------+
                         |
         +---------------+---------------+
         |               |               |
         v               v               v
    GameMap          Player         WaveManager
         |                               |
         |                               |
         v                               v
      Towers  <----------------->  Balloons
```

Each system has a clear responsibility:

* **Render** manages drawing and the main game loop.
* **GameMap** loads and validates maps.
* **Player** stores HP and money.
* **WaveManager** controls enemy spawning.
* **Tower** handles targeting and attacks.
* **Balloon** controls enemy movement and behaviors.

This separation makes the project easier to extend and maintain.

---

# 🎯 Design Goals

The project was designed with the following goals in mind:

* Modular architecture
* Separation of concerns
* Extensibility
* Reusable game components
* Clean object-oriented design
* Easy customization of maps and waves
* Maintainable codebase

---

# 🎮 Gameplay

The game begins with a start screen where the player can launch a new game.

After selecting a map, balloons start spawning in configurable waves and move along the predefined path.

The player must strategically place towers to stop the balloons before they reach the destination.

Each defeated balloon rewards the player with money, which can be spent on building new towers.

The game ends when:

- ✅ All waves are successfully cleared (Victory)
- ❌ The player's HP reaches zero (Game Over)

---

# 🏗 Game Mechanics

## Balloon Types

### 🎈 Normal Balloon

- Standard enemy
- Takes one hit to destroy

---

### 🎈 Pregnant Balloon

A stronger balloon that releases **two Normal Balloons** after being destroyed.

This mechanic increases the challenge by forcing the player to manage multiple enemies after a single kill.

---

## Tower Types

### 🟢 Normal Tower

- Targets the nearest balloon
- Single-target attack

---

### ❄️ Ice Tower

- Freezes balloons temporarily
- Prevents movement for a short duration
- Useful for crowd control

---

### 💣 Bomb Tower

- Deals Area of Effect (AoE) damage
- Damages multiple balloons inside the explosion radius
- Most effective against clustered enemies

---

# 🧠 Game Logic

Several gameplay systems work together:

- Enemy pathfinding based on the loaded map
- Wave spawning system
- Collision detection
- Damage calculation
- Freeze mechanics
- Explosion radius calculation
- Economy system
- HP management
- Game state management (Win/Lose)

---

# 📄 Map Format

The game reads maps from a text file.

Each character represents a specific tile inside the game world.

Example:

```text
#############
S..........E#
#############
```

Where:

| Symbol | Meaning |
|---------|----------|
| S | Spawn point |
| E | Exit point |
| # | Blocked tile |
| . | Walkable path |

> The map is loaded dynamically at runtime.

---

# 🌊 Wave System

Enemy waves are configured independently from the rendering logic.

This design makes balancing the gameplay significantly easier.

Developers can customize:

- Enemy order
- Balloon types
- Wave size
- Difficulty progression

without changing the game engine itself.

---

# 💡 Software Design Decisions

Several architectural decisions were intentionally made during development:

- Separation between rendering and gameplay logic.
- Modular class hierarchy.
- Independent map loading.
- Configurable wave management.
- Reusable tower architecture.
- Shared ownership using `std::shared_ptr`.
- Extensive usage of polymorphism.

These choices improve maintainability and simplify future extensions.

---

# 📚 Lessons Learned

Developing this project provided practical experience with:

- Modern C++ programming
- Object-Oriented Design
- Game Loop implementation
- Resource management
- Memory management using smart pointers
- SFML graphics programming
- Event handling
- Collision detection
- Modular software architecture
- Designing extensible game systems

---

# 🚀 Future Improvements

Potential future enhancements include:

- [ ] Tower upgrade system
- [ ] Additional tower types
- [ ] More balloon varieties
- [ ] More maps
- [ ] Difficulty selection
- [ ] Save & Load functionality
- [ ] Animated projectiles
- [ ] Particle effects
- [ ] Better UI animations
- [ ] Main menu improvements
- [ ] Level editor
- [ ] JSON-based configuration files
- [ ] Cross-platform support (Windows/macOS)

---

# 📦 Assets

This project contains a combination of:

- Self-created assets
- Modified open assets
- Publicly available assets used for educational purposes

If any asset owner requests attribution or removal, please open an Issue.

---

# 🙏 Acknowledgments

This project is inspired by the classic **Bloons Tower Defense** series.

Special thanks to:

- The SFML community
- Open-source asset creators
- Everyone who contributes to open-source software

---

# ⭐ Why This Project?

This repository demonstrates practical experience with:

- Modern C++
- SFML
- Object-Oriented Programming
- Game Architecture
- Resource Management
- Software Design
- Modular Development

The project was developed not only as a university assignment but also as a personal learning experience to improve software engineering and game development skills.

---

# 👤 Author

**Ali**

GitHub: https://github.com/<your-github-username>

This project was developed as part of my journey to improve my skills in:

- Modern C++
- Software Engineering
- Object-Oriented Design
- Game Development
- SFML

I'm continuously improving this project by applying better software design principles and adding new features.

---

# 🤝 Contributing

Contributions are welcome!

If you have suggestions for improvements, bug fixes, or new features, feel free to:

1. Fork the repository
2. Create a feature branch
3. Commit your changes
4. Open a Pull Request

Please keep code clean, documented, and consistent with the existing coding style.

---

# 🐞 Reporting Issues

Found a bug?

Please open an Issue describing:

- Steps to reproduce
- Expected behavior
- Actual behavior
- Screenshots (if applicable)
- Platform information

This helps improve the project for everyone.

---

# 📜 License

This project is licensed under the **MIT License**.

See the [LICENSE](LICENSE) file for more information.

---

# 📌 Repository Status

Current Version:

**v1.0.0**

Project Status:

✅ Completed

Maintenance Status:

🟢 Active

---

# ❤️ Support

If you found this project interesting, consider giving it a ⭐ on GitHub.

It helps the repository reach more developers and motivates future improvements.

---

# 🙌 Final Notes

This repository represents much more than a simple university assignment.

It demonstrates practical experience with:

- Modern C++
- Object-Oriented Programming
- SFML
- Game Development
- Software Architecture
- Resource Management
- Clean Code Principles

The project was designed with extensibility, readability, and maintainability in mind and will continue evolving over time.