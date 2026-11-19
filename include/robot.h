#ifndef ROBOT_H
#define ROBOT_H
#include "maze.h"

#define SLEEP_TIME 10 // ms between drawframes

typedef struct Robot {
    int x;
    int y;
    Direction direction;
} Robot;

void refreshRobot(const Robot *robot, const Maze *maze);
int canMoveForward(const Robot *robot, const Maze *maze);
void forward(Robot *robot, const Maze *maze);
void left(Robot *robot, const Maze *maze);
void right(Robot *robot, const Maze *maze);
int atMarker(const Robot *robot, const Maze *maze);

#endif
