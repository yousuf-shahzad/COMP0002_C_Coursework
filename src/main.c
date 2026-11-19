#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graphics.h"
#include "robot.h"
#include "maze.h"
#include "generate.h"
#include "solver.h"

// command line seed handling
int main(int argc, char *argv[])
{
    if (argc > 3 || (argc > 1 && strcmp(argv[1], "--generate") != 0))
    {
        fprintf(stderr, "Usage: %s [--generate [seed]]\n", argv[0]);
        return EXIT_FAILURE;
    }

    // if seed not specified
    unsigned int seed = 0;
    if (argc == 3)
    {
        char *end;
        errno = 0;
        unsigned long value = strtoul(argv[2], &end, 10); // convert string to unsigned long -> https://forum.arduino.cc/t/string-to-unsigned-long/697936/3
        if (argv[2][0] < '0' || argv[2][0] > '9' ||
            *end != '\0' || errno == ERANGE || value > UINT_MAX) // error handling for invalid inputs -> assisted by Codex
        {
            fprintf(stderr, "Seed must be an unsigned integer.\n"); // fprint to stderr for error messages
            return EXIT_FAILURE;
        }
        seed = (unsigned int)value;
    }

    Maze maze = generateMaze(seed);

    // start at 0,1; always our start point

    Robot myRobot = {0, 1, DIRECTION_RIGHT};
    int cellSize = mazeCellSize(&maze);
    setWindowSize(maze.width * cellSize, maze.height * cellSize);
    drawMaze(&maze);
    refreshRobot(&myRobot, &maze);
    solveMaze(&myRobot, &maze);
    return EXIT_SUCCESS;
}
