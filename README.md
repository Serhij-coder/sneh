# Sneh

A beautiful fullscreen snowflake animation and falling snow visualizer written in C++ using the [raylib](https://www.raylib.com/) graphics library.

## Overview

Sneh is an interactive winter-themed animation application that features:

- **Animated Snowflakes**: 2000+ dynamically animated snowflakes with layered depth effects
- **Falling Snow Physics**: Snowflakes fall realistically, accumulating at the bottom of the screen
- **Background Music**: Atmospheric winter-themed background music
- **Custom Fonts**: Beautiful winter-themed typography
- **High Performance**: Optimized rendering with 165 FPS target
- **Fullscreen Display**: Fullscreen-only application for immersive experience
- **Multi-layer Rendering**: Depth-layered snowflake system for realistic parallax effects

## Installation

Download the pre-built executable for your system from the [Releases](../../releases) page:

- **Linux**: `sneh-linux-x64.tar.gz` - Extract and run `./sneh`
- **Windows**: `sneh-windows-x64.zip` - Extract and run `sneh.exe`

The application will launch in fullscreen mode on your primary display.

## Assets Required

The following asset files must be placed in the project root directory:

- `Motomangucode.ttf` - Debug font (24pt)
- `WinterPath.ttf` - Main winter-themed font (96pt)
- `bg.jpg` - Background image
- `flake.png` - Snowflake texture
- `stackedSnow.png` - Stacked snow texture
- `music1.mp3` - Background music file

## Project Structure

```
sneh/
├── CMakeLists.txt              # Build configuration
├── main.cpp                    # Main application entry point
├── main.hpp                    # Global declarations and shared state
├── SnowFlake.cpp              # Snowflake animation logic
├── FallenSnow.cpp             # Fallen snow accumulation system
├── CongratsText.cpp           # Congratulations text overlay
├── Debug.cpp                  # Debug visualization
├── build.sh                   # Linux/macOS build script
├── build_windows.sh           # Windows cross-compilation script
├── windows-toolchain.cmake    # Windows toolchain configuration
└── external/
    └── raylib/                # raylib graphics library
```

## Features

### Snowflake System
- 4 depth layers for parallax effect
- Customizable particle count (default: 2000)
- Smooth animation and physics simulation
- Variable colors for visual variety

### Audio
- Background music support
- Audio device initialization and management

### UI
- Fullscreen-only display
- 60Hz+ refresh rate support (165 FPS target)
- Dynamic window size detection

### Debug Mode
- Optional debug visualization (toggle with F3 key)
- Real-time performance monitoring

## Controls

The application is primarily a visual experience. Controls:
- **F3**: Toggle debug visualization on/off
- **SPACE**: Speed up (1st level)
- **SHIFT+SPACE**: Speed up (2nd level)
- **ESC**: Exit application (if implemented in platform)
- **Alt+F4** (Windows) / **Cmd+Q** (macOS): Close window

## Dependencies

- **raylib**: Graphics library licensed under zlib license
- **CMake**: Build system
