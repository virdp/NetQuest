# NetQuest 🏰⚔️

A text-based adventure game written in modern C++17. Explore a rich fantasy world, collect items, and navigate through interconnected rooms in this classic-style adventure game.

## Features ✨

- **Rich Game World**: 12 interconnected rooms to explore
- **Item System**: 30+ unique items to discover and collect
- **Smart Navigation**: Bidirectional room connections with multiple pathways
- **Command Parser**: Natural language commands with multiple aliases
- **Inventory Management**: Take, drop, and examine items
- **Modern C++**: Written with C++17 features and best practices

## Game World 🗺️

Explore diverse locations including:
- 🌲 **Forest** - Your starting point in a dense woodland
- 🌞 **Clearing** - A peaceful central hub with multiple paths
- 🕳️ **Cave & Dungeon** - Dark underground areas with secrets
- 🏔️ **Mountain & Tower** - Elevated areas with spectacular views
- 🌊 **Lake & Bridge** - Scenic water locations
- 🌺 **Valley & Garden** - Beautiful natural areas
- 🏛️ **Ruins & Treasury** - Ancient structures hiding treasures

## Commands 🎮

### Movement
- `go <direction>` or just `<direction>`
- Directions: `north`, `south`, `east`, `west`, `up`, `down`
- Short forms: `n`, `s`, `e`, `w`, `u`, `d`

### Items
- `take <item>` - Pick up an item
- `drop <item>` - Drop an item from inventory
- `examine <item>` - Look at an item closely
- `inventory` or `i` - Show your inventory

### Looking Around
- `look` - Describe current location
- `look around`, `items`, `search` - List items in current room

### Other
- `help` or `h` - Show all available commands
- `quit` or `q` - Exit the game

## Building the Game 🔧

### Prerequisites

- **C++17 compatible compiler**:
  - GCC 7.0+ or Clang 5.0+ (Linux/macOS)
  - MSVC 2017+ or MinGW-w64 (Windows)
- **CMake 3.16 or higher**

### Build Instructions

#### Using CMake (Recommended)

```bash
# Clone the repository
git clone https://github.com/virdp/NetQuest.git
cd NetQuest

# Create build directory
mkdir build
cd build

# Configure and build
cmake ..
cmake --build .

# Run the game
./bin/NetQuest        # Linux/macOS
.\bin\NetQuest.exe    # Windows
```

#### Alternative Build Methods

**Linux/macOS with g++:**
```bash
g++ -std=c++17 -Wall -Wextra -I include src/*.cpp -o NetQuest
./NetQuest
```

**Windows with MinGW:**
```cmd
g++ -std=c++17 -Wall -Wextra -I include src/*.cpp -o NetQuest.exe
NetQuest.exe
```

**Windows with MSVC:**
```cmd
cl /EHsc /std:c++17 /I include src/*.cpp /Fe:NetQuest.exe
NetQuest.exe
```

### Build Options

- **Debug build**: `cmake -DCMAKE_BUILD_TYPE=Debug ..`
- **Release build**: `cmake -DCMAKE_BUILD_TYPE=Release ..` (default)

## Project Structure 📁

```
NetQuest/
├── include/                 # Header files
│   ├── Game.h              # Main game controller
│   ├── GameWorld.h         # World management
│   ├── Player.h            # Player character
│   ├── Room.h              # Room system
│   ├── Item.h              # Item system
│   ├── Direction.h         # Direction utilities
│   └── CommandParser.h     # Command parsing
├── src/                    # Source files
│   ├── main.cpp            # Entry point
│   ├── Game.cpp            # Game implementation
│   ├── GameWorld.cpp       # World implementation
│   ├── Player.cpp          # Player implementation
│   ├── Room.cpp            # Room implementation
│   ├── Item.cpp            # Item implementation
│   ├── Direction.cpp       # Direction implementation
│   └── CommandParser.cpp   # Parser implementation
├── build/                  # Build directory (created by CMake)
├── CMakeLists.txt          # CMake configuration
└── README.md               # This file
```

## Architecture 🏗️

NetQuest follows object-oriented design principles with clean separation of concerns:

- **Game**: Main game loop and command processing
- **GameWorld**: Manages rooms and world state
- **Player**: Handles player state and inventory
- **Room**: Individual room management with items and exits
- **Item**: Item properties and behavior
- **CommandParser**: Natural language command interpretation
- **Direction**: Type-safe direction handling with utilities

### Key Design Features

- **Smart Pointers**: Uses `std::shared_ptr` for safe memory management
- **Modern C++**: Leverages C++17 features and STL containers
- **Type Safety**: Enum classes for commands and directions
- **RAII**: Automatic resource management
- **Const Correctness**: Proper const usage throughout

## Sample Gameplay 🎯

```
Welcome to NetQuest!
Type 'help' for available commands.

Welcome to forest!
You are in a dense forest. Tall trees surround you, their branches creating a canopy overhead.
There are 3 items here

> look around

=== Items in this room ===
1. stick
2. mushroom
3. tree (cannot be taken)
===========================

Exits: north 

> take stick
Taken: stick

> north
Welcome to clearing!
You are in a peaceful clearing. Sunlight filters through the trees above.
There are 2 items here

> inventory

== Inventory ==================================
1. stick
That's all you have!
==================================================
```

## Contributing 🤝

Contributions are welcome! Here are some ways you can help:

- **Add new rooms and items** to expand the game world
- **Implement new commands** for more gameplay options
- **Improve the parser** to understand more natural language
- **Add game mechanics** like combat, puzzles, or quests
- **Enhance the UI** with colors or better formatting

## License 📄

This project is open source. Feel free to use, modify, and distribute as needed.

## Future Enhancements 🚀

Potential improvements for future versions:

- 🎲 **Combat System** - Fight monsters and creatures
- 🧩 **Puzzles** - Logic puzzles to solve
- 💾 **Save/Load** - Persistent game state
- 🎨 **Colors** - Colored text output
- 🔧 **Crafting** - Combine items to create new ones
- 🗣️ **NPCs** - Non-player characters with dialogue
- 📜 **Quests** - Structured objectives and storylines
- 🎵 **Sound** - Audio feedback and music

---

**Happy adventuring in NetQuest!** 🏰✨
