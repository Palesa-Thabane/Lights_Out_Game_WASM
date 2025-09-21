# Lights Out Game - WebAssembly Implementation

A classic puzzle game built with C++ and Raylib, compiled to WebAssembly for high-performance browser gaming. This project demonstrates the power of WebAssembly for bringing native-level performance to web applications.

## About the Game

Lights Out is an electronic puzzle game consisting of a 5×5 grid of lights. Pressing any light will toggle it and the four lights adjacent to it (up, down, left, right). The objective is to turn off all the lights on the grid. The puzzle is solvable from any random configuration, making it both challenging and rewarding.

## Key Features

- **High Performance**: C++ game logic compiled to WebAssembly for near-native browser performance
- **Interactive Gameplay**: Responsive click-to-toggle mechanics with smooth animations
- **Smart Puzzle Generation**: Automatically generates solvable puzzles using reverse-engineering algorithms
- **Move Counter**: Track your efficiency and challenge yourself to solve in fewer moves
- **Instant Win Detection**: Game automatically recognizes successful puzzle completion
- **Browser-Native**: Runs entirely in web browsers without plugins or downloads

## Technology Stack

- **Core Logic**: C++ with efficient algorithms and data structures
- **Graphics Framework**: Raylib for cross-platform graphics and input handling
- **Compilation**: Emscripten toolchain for C++ to WebAssembly conversion
- **Web Integration**: HTML5 Canvas rendering with JavaScript event handling
- **Performance**: WebAssembly binary execution at near-native speeds

## Educational Purpose

This project serves as a comprehensive tutorial for the IMY 320 Multimedia Trends course at the University of Pretoria, demonstrating:

- **WebAssembly Concepts**: How high-level languages compile to web-compatible bytecode
- **Cross-Platform Development**: Single codebase running on desktop and web
- **Performance Optimization**: Comparison between JavaScript and WASM execution speeds
- **Modern Web Technologies**: Integration of compiled languages with web platforms
- **Game Development Principles**: State management, user interaction, and algorithm implementation

## Prerequisites

### Development Environment
- **Emscripten SDK**: Latest version for WebAssembly compilation
- **Python 3.x**: Required by Emscripten build system
- **Node.js**: For development server and build tools
- **Modern Web Browser**: Chrome, Firefox, Safari, or Edge with WASM support

### Knowledge Requirements
- Basic C++ programming experience
- Understanding of compilation processes
- Familiarity with web development concepts
- Command line operation skills

## Quick Start

### 1. Environment Setup
```bash
# Install Emscripten SDK
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest --permanent
source ./emsdk_env.sh
```

### 2. Clone and Build
```bash
git clone https://github.com/yourusername/Lights_Out_Game_WASM.git
cd Lights_Out_Game_WASM

# Compile the game
emcc -o lightsoutgame.html main.cpp -Wall -std=c++14 \
  -Os -I./raylib/src -L./raylib/src/web \
  -s USE_GLFW=3 -s ASYNCIFY -s TOTAL_MEMORY=67108864 \
  --shell-file ./raylib/src/shell.html \
  ./raylib/src/web/libraylib.a -DPLATFORM_WEB
```

### 3. Run Locally
```bash
python -m http.server 8000
# Navigate to http://localhost:8000/lightsoutgame.html
```

## Project Structure

```
Lights_Out_Game_WASM/
├── main.cpp                 # Core game logic implementation
├── lightsoutgame.html       # Generated web interface
├── lightsoutgame.js         # Generated JavaScript bindings
├── lightsoutgame.wasm       # Compiled WebAssembly binary
├── lightsoutgame.data       # Game assets and resources
├── raylib/                  # Raylib framework (compiled for web)
│   ├── src/
│   └── web/libraylib.a
├── assets/                  # Game images and sounds
├── docs/                    # Tutorial documentation
└── README.md               # This file
```

## How It Works

### Game Logic (C++)
The core game is implemented in C++ using object-oriented principles:
- **Grid Management**: 5×5 boolean array representing light states
- **Toggle Algorithm**: Efficient neighbor calculation and state updates
- **Win Condition**: Optimized checking for all-lights-off state
- **Puzzle Generator**: Creates solvable configurations through reverse moves

### WebAssembly Compilation
Emscripten transforms C++ source into WebAssembly:
- **LLVM Backend**: Optimizes code for size and performance
- **Memory Management**: Efficient linear memory allocation
- **API Bindings**: Seamless integration with JavaScript and DOM
- **Raylib Integration**: Graphics library compiled alongside game logic

### Web Integration
The browser interface handles:
- **Canvas Rendering**: Hardware-accelerated graphics through WebGL
- **Event Handling**: Mouse clicks translated to grid coordinates  
- **Animation System**: Smooth visual feedback for state changes
- **Responsive Design**: Adaptive layout for different screen sizes

## Performance Benefits

WebAssembly provides significant advantages over pure JavaScript:
- **Execution Speed**: 3-5x faster than equivalent JavaScript code
- **Memory Efficiency**: Direct memory access without garbage collection overhead
- **Predictable Performance**: Consistent frame rates and response times
- **Code Reuse**: Same C++ codebase compiles for web and native platforms

## Game Mechanics

### Basic Rules
1. Click any light to toggle its state (on → off, off → on)
2. Adjacent lights (up, down, left, right) also toggle
3. Edge and corner lights have fewer neighbors
4. Goal: Turn off all lights to win the puzzle

### Strategy Tips
- **Pattern Recognition**: Learn common light patterns and their solutions
- **Corner Strategy**: Corner lights are often key to solutions
- **Parity Analysis**: Some configurations require understanding of mathematical parity
- **Minimal Moves**: Challenge yourself to find the shortest solution path

## Browser Compatibility

- **Chrome 57+**: Full WebAssembly and WebGL support
- **Firefox 52+**: Excellent performance and debugging tools
- **Safari 11+**: Native WebAssembly support on macOS and iOS
- **Edge 16+**: Modern WebAssembly implementation

## Development Notes

### Building from Source
The compilation process requires specific Emscripten flags:
- `USE_GLFW=3`: Enables web-compatible windowing
- `ASYNCIFY`: Allows synchronous-style code in async web environment
- `TOTAL_MEMORY`: Sets WebAssembly linear memory size
- `PLATFORM_WEB`: Activates Raylib's web-specific code paths

### Performance Optimization
- **Compiler Flags**: `-Os` optimizes for size while maintaining speed
- **Memory Layout**: Efficient data structures minimize cache misses  
- **Render Loop**: Optimized drawing reduces unnecessary canvas updates
- **Event Batching**: Groups user inputs to prevent frame drops

## Educational Applications

This project demonstrates key Computer Science concepts:
- **Algorithm Design**: Efficient state management and puzzle solving
- **Data Structures**: Multi-dimensional arrays and boolean logic
- **Compilation Theory**: Source-to-bytecode transformation processes
- **System Architecture**: Virtual machines and runtime environments
- **Web Technologies**: Modern browser capabilities and performance

## Contributing

This project serves as an educational resource. Improvements welcome:
- **Code Optimization**: More efficient algorithms or data structures
- **Visual Enhancements**: Improved graphics or animation effects
- **Documentation**: Clearer explanations or additional examples
- **Platform Support**: Additional compilation targets or frameworks

## License

MIT License - See LICENSE file for details.

## Acknowledgments

- **University of Pretoria**: IMY 320 course framework
- **Raylib Community**: Excellent cross-platform game development library
- **Emscripten Team**: Powerful C++ to WebAssembly compilation tools
- **WebAssembly Working Group**: Standardization of web compilation targets

---

*This project demonstrates how traditional programming languages can seamlessly integrate with modern web platforms, showcasing the future of high-performance web applications.*