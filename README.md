# COMP0002 C Maze Robot

This program generates and solves a random maze in DrawApp. The generator starts with a grid of walls, carves passages in a random order and backtracks when it reaches a dead end. It opens an entrance on the left edge and places the exit marker on the right.

DrawApp keeps the maze on the background while a Pac-Man-style robot moves on the foreground. The robot turns right when that path is clear, goes straight if it can, and turns left when both paths are blocked. It stops when it reaches the exit marker.

## Build and run

You need GCC and Java 21 or later. Put the supplied `graphics.c` in `src/`, `graphics.h` in `include/`, and `drawapp-5.0.jar` in the project root.

From the project root, in a shell such as Bash:

```sh
gcc -std=c11 -Wall -Wextra -Iinclude src/*.c -o maze
./maze | java -jar drawapp-5.0.jar
```

To repeat a maze on the same setup, pass a nonzero seed:

```sh
./maze --generate 123 | java -jar drawapp-5.0.jar
```

If GCC produces `maze.exe`, run `./maze.exe` instead of `./maze`.

## References

- Recursive backtracking for maze generation. [Professor L, *Maze Generation Algorithms – An Exploration*](https://professor-l.github.io/mazes/)
- Fisher–Yates shuffle for the order in which the generator tries directions. [GeeksforGeeks, *Fisher–Yates shuffle*](https://www.geeksforgeeks.org/dsa/shuffle-a-given-array-using-fisher-yates-shuffle-algorithm/)
- Choosing a maze size from a range with `rand()`. [GeeksforGeeks, *rand() in C*](https://www.geeksforgeeks.org/c/c-rand-function/)
- Background on numeric string conversion and the `strtoul()` documentation used to check seed parsing. [Arduino Forum, *String to unsigned long*](https://forum.arduino.cc/t/string-to-unsigned-long/697936) · [GNU C Library, *Parsing of Integers*](https://sourceware.org/glibc/manual/latest/html_node/Parsing-of-Integers.html)
- OpenAI Codex assisted with validating the command-line seed in `src/main.c` and drawing the Pac-Man-style robot in `src/robot.c`.
