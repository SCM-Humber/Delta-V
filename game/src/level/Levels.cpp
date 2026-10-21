#include "level/Levels.h"

// ============================================================================
// LEVEL DESIGN FILE
//
// The screen is 1920 x 1080. (0,0) is the top-left corner.
//
//   level.AddWall(x, y, width, height);
//
// x, y is the TOP-LEFT corner of the wall.
// To remove an obstacle, delete its AddWall line.
// Keep walls at least ~20 pixels thick so ships can't skip through.
// ============================================================================

void LoadTestLevel(Level& level) {
    level.Clear();

    // Outer border (x, y, width, height)
    level.SetBounds(20, 20, 1880, 1040);

    // Where the player starts
    level.SetSpawn(960, 200);

    // Walls
    level.AddWall(810, 440, 300, 200);   // center block
    level.AddWall(300, 300, 300,  60);   // upper-left bar
    level.AddWall(1320, 720, 300, 60);   // lower-right bar
}
