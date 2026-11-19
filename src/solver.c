#include "solver.h"

// make a mini probe -> checks if robot can move forward after turning right
// do this to avoid changing actual robot state and direction and prevent the wall hugger from getting stuck
static int isWallRight(const Robot *robot, const Maze *maze) {
    Robot probe = *robot;
    probe.direction = (probe.direction + 1) % DIRECTION_COUNT;
    return !canMoveForward(&probe, maze); // true if wall, false if clear
}

// right hand wall hugger
void solveMaze(Robot *robot, const Maze *maze) {
    while (!atMarker(robot, maze)) {
        if (!isWallRight(robot, maze)) {
            right(robot, maze);
            forward(robot, maze);
        } else if (canMoveForward(robot, maze)) {
            forward(robot, maze);
        } else {
            left(robot, maze);
        }
    }
}

