#ifndef MAZE_H
#define MAZE_H

#define WINDOW_HEIGHT 500
#define WINDOW_WIDTH 500

#define MAX_MAZE_DIMENSION 50
#define MIN_MAZE_DIMENSION 40

enum MazeCell {
    MAZE_PASSAGE,
    MAZE_WALL,
    MAZE_EXIT
}; // cell types

typedef enum {
    DIRECTION_UP,
    DIRECTION_RIGHT,
    DIRECTION_DOWN,
    DIRECTION_LEFT,
    DIRECTION_COUNT
} Direction; // direction enum

extern const int DIRECTION_X[DIRECTION_COUNT]; // offsets for each direction
extern const int DIRECTION_Y[DIRECTION_COUNT];

typedef struct Maze {
    int height;
    int width;
    enum MazeCell array[MAX_MAZE_DIMENSION][MAX_MAZE_DIMENSION];
} Maze;

int mazeCellSize(const Maze *maze);
void drawMaze(const Maze *maze);

#endif
