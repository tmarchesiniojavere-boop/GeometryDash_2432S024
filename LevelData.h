// Level data for Geometry Dash ESP32-WROOM 2.4" LCD
// Contains level definitions and obstacle patterns

#ifndef LEVEL_DATA_H
#define LEVEL_DATA_H

// Constants
const int GroundY = 280;

// Obstacle types
enum ObstacleType {
  SPIKE,
  PLATFORM,
  JUMP_PAD
};

// Obstacle structure
struct Obstacle {
  int x;
  int y;
  int width;
  int height;
  ObstacleType type;
  int color;
};

// Level structure for storing obstacle patterns
struct LevelPattern {
  int obstacleCount;
  Obstacle obstacles[50]; // Maximum 50 obstacles per level
};

// Stereo Madness - Level 1 (Easy)
// Basic introduction with spikes and platforms
LevelPattern stereoMadness = {
  15, // obstacleCount
  {
    // Initial spikes (start closer to player)
    {200, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {250, GroundY - 20, 20, 20, SPIKE, 0xF800},
    
    // First platform jump
    {350, GroundY - 60, 40, 10, PLATFORM, 0x8410},
    {400, GroundY - 20, 20, 20, SPIKE, 0xF800},
    
    // Double spike gap
    {500, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {550, GroundY - 20, 20, 20, SPIKE, 0xF800},
    
    // Platform section
    {650, GroundY - 80, 40, 10, PLATFORM, 0x8410},
    {700, GroundY - 60, 40, 10, PLATFORM, 0x8410},
    {750, GroundY - 40, 40, 10, PLATFORM, 0x8410},
    
    // Jump pad introduction
    {850, GroundY - 20, 30, 10, JUMP_PAD, 0xFFE0},
    {900, GroundY - 20, 20, 20, SPIKE, 0xF800},
    
    // Final challenge
    {1000, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1050, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1100, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1150, GroundY - 20, 20, 20, SPIKE, 0xF800}
  }
};

// Back on Track - Level 2 (Normal)
// Introduces jump pads and more complex patterns
LevelPattern backOnTrack = {
  20,
  {
    // Starting spikes
    {300, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {350, GroundY - 20, 20, 20, SPIKE, 0xF800},
    
    // Jump pad sequence
    {450, GroundY - 20, 30, 10, JUMP_PAD, 0xFFE0},
    {500, GroundY - 60, 40, 10, PLATFORM, 0x8410},
    {550, GroundY - 20, 20, 20, SPIKE, 0xF800},
    
    // Double jump pad
    {650, GroundY - 20, 30, 10, JUMP_PAD, 0xFFE0},
    {700, GroundY - 20, 30, 10, JUMP_PAD, 0xFFE0},
    {750, GroundY - 20, 20, 20, SPIKE, 0xF800},
    
    // Platform maze
    {850, GroundY - 80, 30, 10, PLATFORM, 0x8410},
    {900, GroundY - 60, 30, 10, PLATFORM, 0x8410},
    {950, GroundY - 40, 30, 10, PLATFORM, 0x8410},
    {1000, GroundY - 20, 20, 20, SPIKE, 0xF800},
    
    // Jump pad to spike
    {1100, GroundY - 20, 30, 10, JUMP_PAD, 0xFFE0},
    {1150, GroundY - 60, 20, 20, SPIKE, 0xF800},
    
    // Final spikes
    {1250, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1300, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1350, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1400, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1450, GroundY - 20, 20, 20, SPIKE, 0xF800}
  }
};

// Polargeist - Level 3 (Hard)
// Introduces yellow jump orbs and complex timing
LevelPattern polargeist = {
  25,
  {
    // Quick spike start
    {300, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {330, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {360, GroundY - 20, 20, 20, SPIKE, 0xF800},
    
    // Jump orb sequence
    {450, GroundY - 20, 25, 8, JUMP_PAD, 0xFFE0},
    {480, GroundY - 60, 20, 20, SPIKE, 0xF800},
    {520, GroundY - 20, 25, 8, JUMP_PAD, 0xFFE0},
    {550, GroundY - 100, 20, 20, SPIKE, 0xF800},
    
    // Platform jumping
    {650, GroundY - 80, 25, 10, PLATFORM, 0x8410},
    {700, GroundY - 60, 25, 10, PLATFORM, 0x8410},
    {750, GroundY - 40, 25, 10, PLATFORM, 0x8410},
    {800, GroundY - 20, 20, 20, SPIKE, 0xF800},
    
    // Jump orb chain
    {850, GroundY - 20, 25, 8, JUMP_PAD, 0xFFE0},
    {900, GroundY - 20, 25, 8, JUMP_PAD, 0xFFE0},
    {950, GroundY - 20, 25, 8, JUMP_PAD, 0xFFE0},
    {1000, GroundY - 80, 20, 20, SPIKE, 0xF800},
    
    // Mixed challenge
    {1100, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1150, GroundY - 40, 30, 10, PLATFORM, 0x8410},
    {1200, GroundY - 20, 25, 8, JUMP_PAD, 0xFFE0},
    {1250, GroundY - 60, 20, 20, SPIKE, 0xF800},
    
    // Final intense section
    {1350, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1380, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1410, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1440, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1470, GroundY - 20, 20, 20, SPIKE, 0xF800},
    {1500, GroundY - 20, 20, 20, SPIKE, 0xF800}
  }
};

// Function declaration for loading level data
void loadLevelData(int levelNum);

#endif // LEVEL_DATA_H
