# Particle Simulator

![Particle Simulator Demo](ParticleSimGif.gif)

A C++ sandbox-style **particle simulation** built with **raylib**, where different materials (such as sand and water) interact using simple physics rules.  
The simulation is rendered in real time and allows you to paint, erase, and switch particle types interactively.

This project was built to explore:
- grid-based simulation
- basic collision
- real-time rendering
- input handling
- 
---

## Features

- **Real-time particle simulation**
- **Multiple particle types (e.g., sand, water)**
- **Interactive painting and erasing**
- **Adjustable brush size**
- **On-screen controls and status display**

---

## Controls

### General
- **SPACE** – Change particle type
- **B** – Change brush radius
- **N** – Toggle eraser mode

### Mouse
- **Left Click / Hold** – Paint particles
- **Left Click (with Eraser Mode ON)** – Erase particles

---

## Build Instructions

### Requirements
- C++17 compatible compiler
- **raylib**
- CMake

### Build (Example)

```bash
git clone https://github.com/RodrigoGaudeoso/ParticleSimulator.git
cd ParticleSimulator
mkdir build && cd build
cmake ..
cmake --build .