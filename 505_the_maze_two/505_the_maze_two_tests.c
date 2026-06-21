//
// Created by Ryan Vimba on 6/21/26.
//
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

#include "505_the_maze_two.h"

#define LARGE_N 50

// Allocates a rows x cols maze with every cell open (0).
// Caller frees with free_maze(). Asserts on allocation failure (test code).
static int **alloc_maze(int rows, int cols) {
    int **maze = calloc(rows, sizeof(*maze));
    assert(maze != NULL);
    for (int i = 0; i < rows; i++) {
        maze[i] = calloc(cols, sizeof(**maze));
        assert(maze[i] != NULL);
    }
    return maze;
}

static void free_maze(int **maze, int rows) {
    for (int i = 0; i < rows; i++) {
        free(maze[i]);
    }
    free(maze);
}

// happy path test
int test1() {
    int maze_col_size[5] = {5,5,5,5,5};
    int **maze = calloc(5, sizeof(*maze));
    for (int i = 0; i < 5; i++) {
        maze[i] = calloc(5, sizeof(**maze));
        if (i == 0) maze[i][2] = 1;
        else if (i == 2) maze[i][3] = 1;
        else if (i == 3) {
            maze[i][0] = 1;
            maze[i][1] = 1;
            maze[i][3] = 1;
            maze[i][4] = 1;
        }
    }

    int start[2] = {0, 4};
    int destination[2] = {4, 4};
    int result = shortest_distance(maze, 5, maze_col_size, start, 2, destination, 2);

    for (int i = 0; i < 5; i++) {
        free(maze[i]);
    }
    free(maze);

    assert(result == 12);
    return 0;
}

// test unreachable destination
// In a fully open 3x3 grid the ball can only stop at the corners (it rolls
// through everything else), so the center can never be reached -> -1.
int test2() {
    int maze_col_size[3] = {3, 3, 3};
    int **maze = alloc_maze(3, 3);

    int start[2] = {0, 0};
    int destination[2] = {1, 1};
    int result = shortest_distance(maze, 3, maze_col_size, start, 2, destination, 2);

    free_maze(maze, 3);

    assert(result == -1);
    return 0;
}

// test large maze
// Fully open N x N grid, corner to opposite corner: two rolls of length N-1,
// so the shortest distance is 2 * (N - 1). Also stresses the queue with
// N*N capacity.
int test3() {
    int maze_col_size[LARGE_N];
    for (int i = 0; i < LARGE_N; i++) {
        maze_col_size[i] = LARGE_N;
    }
    int **maze = alloc_maze(LARGE_N, LARGE_N);

    int start[2] = {0, 0};
    int destination[2] = {LARGE_N - 1, LARGE_N - 1};
    int result = shortest_distance(maze, LARGE_N, maze_col_size, start, 2, destination, 2);

    free_maze(maze, LARGE_N);

    assert(result == 2 * (LARGE_N - 1));
    return 0;
}

// test tiny maze
// Smallest grid that still requires movement: 2x2 open, corner to opposite
// corner -> two rolls of length 1 -> 2.
int test4() {
    int maze_col_size[2] = {2, 2};
    int **maze = alloc_maze(2, 2);

    int start[2] = {0, 0};
    int destination[2] = {1, 1};
    int result = shortest_distance(maze, 2, maze_col_size, start, 2, destination, 2);

    free_maze(maze, 2);

    assert(result == 2);
    return 0;
}

// test start == destination
// The ball is already at the destination, so the distance is 0.
int test5() {
    int maze_col_size[2] = {2, 2};
    int **maze = alloc_maze(2, 2);

    int start[2] = {0, 0};
    int destination[2] = {0, 0};
    int result = shortest_distance(maze, 2, maze_col_size, start, 2, destination, 2);

    free_maze(maze, 2);

    assert(result == 0);
    return 0;
}

int main(void) {
    test1();
    test2();
    test3();
    test4();
    test5();
    printf("All tests passed.\n");
    return 0;
}
