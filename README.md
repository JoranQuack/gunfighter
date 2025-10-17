# ENCE260-25 Project: Shooter Game

A two-player shooter game implemented in C for the ATmega32u2 microcontroller. This was inspired by the [Bandai Gunfighter game](https://www.youtube.com/watch?v=IRj2YiJJ10M).

## Authors
- Joran Le Quellec (jle209)
- Aiswarya Subash (asu106)

### AI Declaration

AI was used alongside researching to help debug the code, and GitHub Copilot Autocomplete was turned on at times during development.

## Game Description

Real-time two-player shooter game where the two players control characters on opposite sides of the screen (with both IR interfaces facing each other on both screens). Players can move left and right and shoot bullets at each other. The first player to reach 10 points wins the game.

### Instructions

Players should hold each board with the IR interface facing away from them, and the opponent board and player mirroring directly opposite them.

### Gameplay Features
- Player movement (left/right)
- Shooting mechanics with cooldown
- Bullet and player collision detection
- Score tracking (2 points per hit)
- IR communication between two devices
- Game state management

### Controls
- **East/West**: Move player (left/right)
- **Push**: Shoot bullet
- **Push** (at start screen): Ready up
- **Push** (at end screen): Restart game

## Project Structure

```
├── game.c              # Main game file with task scheduling
├── game_logic.c/h      # Core game logic and state management
├── game_display.c/h    # Display handling and rendering
├── game_comms.c/h      # IR communication between devices
├── game_config.h       # Centralised configuration constants
├── player.c/h          # Player movement and state management
├── bullet.c/h          # Bullet physics and management
├── start_screen.c/h    # Start screen with ready-up functionality
├── score_screen.c/h    # Score display between rounds
├── end_screen.c/h      # End game screen with restart option
├── Makefile            # Build configuration for AVR
├── compile_flags.txt   # Compiler flags for development tools
└── README              # This file
```

## Installation Instructions

```bash
# Clone required external modules repository
git clone https://eng-git.canterbury.ac.nz/rmc84/ence260-ucfk4.git

# Go to assignment directory
cd assignment

# Clone this repository
git clone https://eng-git.canterbury.ac.nz/ence260-2025/Group212.git

# Go to required repository to make the program
cd Group212
```

## Build Instructions

### Prerequisites
- AVR GCC toolchain
- AVR-specific drivers and utilities from cloned [ence260-ucfk4 repository](https://eng-git.canterbury.ac.nz/rmc84/ence260-ucfk4) (included in `/drivers`, `/utils`, and tinygl font modules included in `/fonts`)
- DFU programmer for flashing to device

### Building the Project

```bash
# Clean previous builds
make clean

# Compile the project
make

# Program the device (requires device in DFU mode)
make program
```

## Game States
- **Start**: Initial screen, waiting for both players to ready up
- **InGame**: Active gameplay with movement and shooting
- **ShowScores**: Display scores after each hit
- **End**: Game over screen with restart option

## Hardware Requirements (x2)
- UCFK4
    - ATmega32u2 microcontroller
    - LED matrix display
    - Navigation switch (5-way)
    - IR transmitter/receiver
    - Status LED
- USB mini-B cable
- Computer capable of interfacing with DFU programmer to flash to device
