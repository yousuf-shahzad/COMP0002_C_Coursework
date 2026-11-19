#include "graphics.h"
#include "robot.h"

static int isInsideMaze(const Maze *maze, int x, int y) {
    return x >= 0 && x < maze->width && y >= 0 && y < maze->height; // helper function
}

int canMoveForward(const Robot *robot, const Maze *maze) {
    if ((unsigned int)robot->direction >= DIRECTION_COUNT ||
        !isInsideMaze(maze, robot->x, robot->y)) {
        return 0;
    }

    int nextX = robot->x + DIRECTION_X[robot->direction];
    int nextY = robot->y + DIRECTION_Y[robot->direction];
    return isInsideMaze(maze, nextX, nextY) && maze->array[nextY][nextX] != MAZE_WALL;
}

void forward(Robot *robot, const Maze *maze) {
    if (canMoveForward(robot, maze)) {
        robot->x += DIRECTION_X[robot->direction];
        robot->y += DIRECTION_Y[robot->direction];
        refreshRobot(robot, maze);
    }
}

void left(Robot *robot, const Maze *maze) {
    robot->direction = (robot->direction + DIRECTION_COUNT - 1) % DIRECTION_COUNT;
    refreshRobot(robot, maze);
}

void right(Robot *robot, const Maze *maze) {
    robot->direction = (robot->direction + 1) % DIRECTION_COUNT;
    refreshRobot(robot, maze);
}

int atMarker(const Robot *robot, const Maze *maze) {
    return isInsideMaze(maze, robot->x, robot->y) &&
           maze->array[robot->y][robot->x] == MAZE_EXIT;
}

static void drawRobot(const Robot *robot, const Maze *maze) {
    // draws pacman style shape -> assisted by Codex
    const int startAngles[DIRECTION_COUNT] = {120, 30, 300, 210};
    int cellSize = mazeCellSize(maze);
    int diameter = cellSize * 3 / 4;
    int inset = (cellSize - diameter) / 2;
    int pixelX = robot->x * cellSize + inset;
    int pixelY = robot->y * cellSize + inset;

    foreground();
    setColour(red);
    fillArc(pixelX, pixelY, diameter, diameter, startAngles[robot->direction], 300);
}

void refreshRobot(const Robot *robot, const Maze *maze) {
    // redraws robot for animation
    sleep(SLEEP_TIME);
    foreground();
    clear();
    drawRobot(robot, maze);
}
