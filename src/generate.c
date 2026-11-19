#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "graphics.h"
#include "generate.h"

static void initialiseMaze(Maze *maze); // define here as they are static funcs
static void carveWalls(int x, int y, Maze *maze);
static void addEntranceAndExit(Maze *maze);

Maze generateMaze(unsigned int seed)
{
    if (seed == 0)
    {
        seed = (unsigned int)time(NULL);
    }

    // seed display
    srand(seed);
    char seedBuffer[256];
    snprintf(seedBuffer, sizeof(seedBuffer), "Seed: %u", seed);
    message(seedBuffer);
    message("\n");

    Maze finalMaze;
    initialiseMaze(&finalMaze);

    carveWalls(1, 1, &finalMaze);
    addEntranceAndExit(&finalMaze);

    return finalMaze;
}

// dfs wall carving
static void carveWalls(int x, int y, Maze *maze)
{
    if (x <= 0 || x >= maze->width - 1 ||
        y <= 0 || y >= maze->height - 1)
    {
        return;
    }

    Direction directions[DIRECTION_COUNT] = {
        DIRECTION_UP, DIRECTION_RIGHT, DIRECTION_DOWN, DIRECTION_LEFT
    };

    maze->array[y][x] = MAZE_PASSAGE;

    // shuffle direction we move in -> https://www.geeksforgeeks.org/dsa/shuffle-a-given-array-using-fisher-yates-shuffle-algorithm/
    for (int i = DIRECTION_COUNT - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        Direction temporary = directions[i];
        directions[i] = directions[j];
        directions[j] = temporary;
    }

    for (int i = 0; i < DIRECTION_COUNT; i++)
    {
        Direction direction = directions[i];

        int nextX = x + 2 * DIRECTION_X[direction];
        int nextY = y + 2 * DIRECTION_Y[direction];

        if (nextX <= 0 || nextX >= maze->width - 1 ||
            nextY <= 0 || nextY >= maze->height - 1)
        {
            continue;
        }

        if (maze->array[nextY][nextX] == MAZE_WALL)
        {
            // destroy wall in between nodes
            int wallX = x + DIRECTION_X[direction];
            int wallY = y + DIRECTION_Y[direction];
            maze->array[wallY][wallX] = MAZE_PASSAGE;

            carveWalls(nextX, nextY, maze);
        }
    }
}

static void addEntranceAndExit(Maze *maze)
{
    maze->array[1][0] = MAZE_PASSAGE;
    maze->array[maze->height - 2][maze->width - 1] = MAZE_EXIT;
}

static int generateRandomNumber(int lowerBound, int upperBound)
{
    return rand() % (upperBound - lowerBound + 1) + lowerBound; // algorithm based on: https://www.geeksforgeeks.org/c/c-rand-function/
}

static void initialiseMaze(Maze *maze)
{
    // we use only odd dimensions for this
    maze->height = 2 * generateRandomNumber(
                           MIN_MAZE_DIMENSION / 2,
                           (MAX_MAZE_DIMENSION - 1) / 2) +
                   1;
    maze->width = maze->height;

    for (int i = 0; i < maze->height; i++)
    {
        for (int j = 0; j < maze->width; j++)
        {
            maze->array[i][j] = MAZE_WALL;
        }
    }
}
