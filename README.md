# Pong Game in C++

This project is a simple implementation of the classic Pong game built using C++ and the Raylib graphics library. It demonstrates real-time game development concepts including object-oriented design, collision detection, and basic AI behavior.

## Description

The game consists of a player-controlled paddle on the right side and a computer-controlled paddle on the left. A ball moves across the screen, bouncing off the top and bottom boundaries as well as the paddles. The objective is to prevent the ball from passing your paddle while trying to score points against the CPU.

## Features

- Real-time gameplay with smooth movement
- Player controls using keyboard input (arrow keys)
- CPU paddle that follows the ball using simple logic
- Ball physics with collision detection
- Score tracking for both player and CPU
- Clean graphical interface using Raylib

## Concepts Used

- Object-Oriented Programming using classes for ball and paddles
- Collision detection between shapes
- Game loop and frame updates
- Basic AI movement for CPU paddle
- Rendering graphics using Raylib

## How It Works

The game runs in a continuous loop where:
- The ball position is updated every frame
- Player input controls the right paddle
- The CPU paddle tracks the ball position
- Collisions reverse the ball direction
- Scores update when the ball crosses screen boundaries

## Requirements

- C++ compiler
- Raylib library

