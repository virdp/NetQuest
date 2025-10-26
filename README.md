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

### Quick Build Instructions

```bash
# 1. Clone the repository
git clone https://github.com/virdp/NetQuest.git
cd NetQuest

# 2. Create and enter build directory
mkdir build
cd build

# 3. Configure with CMake
cmake ..

# 4. Build the project
cmake --build .

# 5. Run the game
./bin/NetQuest        # Linux/macOS
.\bin\NetQuest.exe    # Windows
```

### Build Types

```bash
# Debug build (for development)
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .

# Release build (optimized, default)
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
```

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

### Class Diagram

```
┌─────────────────┐
│      Game       │ ◄─── Main Controller
├─────────────────┤
│ - world         │ ────┐ 
│ - running       │     │
├─────────────────┤     │
│ + run()         │     │
│ + processCmd()  │     │
│ + takeItem()    │     │
│ + dropItem()    │     │
└─────────────────┘     │
                        │
                        ▼
┌─────────────────┐   ┌─────────────────┐
│   GameWorld     │   │ CommandParser   │ ◄─── Static Utilities
├─────────────────┤   ├─────────────────┤
│ - rooms         │   │ <<static>>      │
│ - player        │   ├─────────────────┤
├─────────────────┤   │ + parseCommand()│
│ + createRoom()  │   │ + tokenize()    │
│ + linkRooms()   │   │ + getTarget()   │
│ + movePlayer()  │   └─────────────────┘
│ + getPlayer()   │
└─────────────────┘
         │ 1
         │ manages
         ▼ *
┌─────────────────┐   ┌─────────────────┐
│      Room       │   │     Player      │
├─────────────────┤   ├─────────────────┤
│ - name          │   │ - name          │
│ - description   │   │ - currentRoom ──┼──► Room
│ - items         │   │ - inventory     │
│ - exits         │   │ - health        │
│ - visited       │   │ - score         │
├─────────────────┤   ├─────────────────┤
│ + addItem()     │   │ + moveTo()      │
│ + removeItem()  │   │ + takeItem()    │
│ + getExit()     │   │ + dropItem()    │
│ + describe()    │   │ + getInventory()│
└─────────────────┘   └─────────────────┘
         │ 1                   │ *
         │ contains            │ contains
         ▼ *                   ▼ *
┌─────────────────┐   ┌─────────────────┐
│      Item       │   │      Item       │
├─────────────────┤   │   (same class)  │
│ - name          │   └─────────────────┘
│ - description   │
│ - isPortable    │   ┌─────────────────┐
│ - weight        │   │ DirectionUtil   │ ◄─── Static Utilities  
├─────────────────┤   ├─────────────────┤
│ + getName()     │   │ <<static>>      │
│ + examine()     │   ├─────────────────┤
│ + getPortable() │   │ + isValidDir()  │
└─────────────────┘   │ + getOpposite() │
                      └─────────────────┘
```

### Class Responsibilities

- **Game**: Main controller, handles user input/output and game loop
- **GameWorld**: Manages the world state, rooms, and player placement  
- **Player**: Tracks player state (location, inventory, stats)
- **Room**: Manages individual room state (items, exits, descriptions)
- **Item**: Represents game objects with properties and behaviors
- **CommandParser**: Parses natural language into game commands
- **DirectionUtil**: Handles direction validation and conversions

### Key Design Features

- **Smart Pointers**: Uses `std::shared_ptr` for safe memory management
- **Modern C++**: Leverages C++17 features and STL containers
- **Type Safety**: Enum classes for commands and directions
- **RAII**: Automatic resource management
- **Const Correctness**: Proper const usage throughout
- **Single Responsibility**: Each class has one clear purpose
- **Loose Coupling**: Classes interact through well-defined interfaces

## Sample Gameplay 🎯

Here's a complete example session showing what you can do in NetQuest:

```
$ ./NetQuest
Enter your name: Alice
Welcome to NetQuest!
Type 'help' for available commands.

Welcome to forest!
You are in a dense forest. Tall trees surround you, their branches creating a canopy overhead.
There are 3 items here

> help

=== NetQuest Help ===
Movement:
  go <direction>, <direction> - Move in a direction
  north, n, south, s, east, e, west, w, up, u, down, d

Items:
  take <item> - Pick up an item
  drop <item> - Drop an item
  examine <item> - Look at an item closely
  inventory, i - Show your inventory

Looking around:
  look - Describe current location
  look around, look items, items - List items in current room
  search - Search current room for items

Other:
  help, h - Show this help
  quit, q - Exit the game
====================

> look around

=== Items in this room ===
1. stick
2. mushroom
3. tree (cannot be taken)
===========================

Exits: north 

> take stick
Taken: stick

> take tree
You can't take that!

> examine mushroom
A red spotted mushroom. It looks poisonous

> inventory

== Inventory ==================================
1. stick
That's all you have!
==================================================

> north
Welcome to clearing!
You are in a peaceful clearing. Sunlight filters through the trees above.
There are 2 items here

> look around

=== Items in this room ===
1. flower
2. rock
===========================

Exits: east west north south 

> east
Welcome to cave!
You are in a dark cave. Water drips from the ceiling and echoes through the chambers.
There are 3 items here

> take crystal
Taken: crystal

> go invalidDirection
Invalid direction: invalidDirection

> take nonExistentItem
There's no nonExistentItem here.

> quit
Are you sure you want to quit? (y/n): y
Thanks for playing NetQuest!
```

## Current Functionality Status 📊

### ✅ **Fully Implemented & Working**
- **Complete game world**: 12 interconnected rooms with detailed descriptions
- **Item system**: 30+ items with portable/fixed properties and descriptions
- **Movement system**: Full directional movement with bidirectional room linking
- **Inventory management**: Take, drop, examine items
- **Command parsing**: Natural language commands with aliases
- **Room exploration**: Look around, search for items, list exits
- **Input validation**: Invalid commands and edge cases handled
- **Help system**: Comprehensive command reference
- **Save-free gameplay**: Complete sessions without persistence

### ⚠️ **Working but Could Be Enhanced**
- **Error messages**: Basic but could be more descriptive
- **Item descriptions**: Good variety but could be expanded
- **Command aliases**: Covers most cases but could handle more variations

### 🧪 **Edge Cases Handled**
- **Empty input**: Prompts for command
- **Invalid directions**: Clear error message with suggestion
- **Missing items**: Helpful error with suggestion to look around
- **Fixed items**: Cannot take immovable objects
- **Case insensitive**: Item names work regardless of case
- **Empty inventory**: Graceful handling when inventory is empty
- **Invalid commands**: Shows the unrecognized command and suggests help

### 🚧 **Planned for Future Versions**
- **Save/Load system**: Persistent game state
- **Combat system**: Fight creatures and monsters  
- **Quest system**: Structured objectives and storylines
- **NPC system**: Non-player characters with dialogue
- **Puzzle mechanics**: Logic puzzles and challenges
- **Crafting system**: Combine items to create new ones
- **Networking support**: Multiplayer capabilities
- **Enhanced UI**: Colors, better formatting, sound effects

## Contributing 🤝

Contributions are welcome! Here are some ways you can help:

- **Add new rooms and items** to expand the game world
- **Implement new commands** for more gameplay options
- **Improve the parser** to understand more natural language
- **Add game mechanics** like combat, puzzles, or quests
- **Enhance the UI** with colors or better formatting

## Networking Readiness 🌐

NetQuest is architected with future networking capabilities in mind:

### Current Architecture Benefits
- **Decoupled Input/Output**: Game logic is separated from console I/O in the Game class
- **Stateless Command Parser**: Can easily parse commands from any input source
- **Centralized World State**: GameWorld owns all game state, making synchronization easier
- **Clear Message Flow**: Commands flow through well-defined interfaces

### Networking Preparation
To add multiplayer support, the following changes would be needed:

1. **Replace Console I/O**: Game class currently handles console input/output
   - Create an abstract `InputOutput` interface
   - Implement `ConsoleIO` and `NetworkIO` classes
   - Inject the appropriate implementation into Game

2. **Add Player Management**: Currently single-player focused
   - Extend GameWorld to manage multiple players
   - Add player identification to commands
   - Implement player sessions and state management

3. **Message Protocol**: Define network message format
   - Command messages (player input)
   - State update messages (world changes)
   - Event notifications (other players' actions)

4. **Synchronization**: Ensure thread-safe access to game state
   - Add mutex protection to GameWorld operations
   - Implement proper locking for room and player state

### Example Network Interface Design
```cpp
class InputOutput {
public:
    virtual std::string getInput() = 0;
    virtual void sendOutput(const std::string& message) = 0;
    virtual ~InputOutput() = default;
};

class NetworkIO : public InputOutput {
    // Socket-based implementation
};

class Game {
    std::unique_ptr<InputOutput> io;  // Injected interface
    // ... rest of class unchanged
};
```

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
