#include "graphics.h"
#include "maze.h"

const int DIRECTION_X[DIRECTION_COUNT] = {0, 1, 0, -1};
const int DIRECTION_Y[DIRECTION_COUNT] = {-1, 0, 1, 0};

// make sure there is no weird overlap, and maze fits window size
int mazeCellSize(const Maze *maze) {
    int maxWidth = WINDOW_WIDTH / maze->width;
    int maxHeight = WINDOW_HEIGHT / maze->height;
    return maxWidth < maxHeight ? maxWidth : maxHeight; // return smaller one because then we fit both dimensions
}

void drawMaze(const Maze *maze) {
    int cellSize = mazeCellSize(maze);
    // draw all non moving parts on bg
    background();
    setColour(black);
    for (int row = 0; row < maze->height; row++) {
        for (int column = 0; column < maze->width; column++) {
            int x = column * cellSize;
            int y = row * cellSize;
            drawRect(x, y, cellSize, cellSize);

            if (maze->array[row][column] == MAZE_WALL) {
                fillRect(x, y, cellSize, cellSize);
            } else if (maze->array[row][column] == MAZE_EXIT) {
                setColour(gray);
                fillRect(x, y, cellSize, cellSize);
                setColour(black);
            }
        }
    }
    foreground();
}
