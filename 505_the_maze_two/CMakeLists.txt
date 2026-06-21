# Test runner for "505 The Maze II". The solution and tests compile together;
# the test file provides main().
add_executable(maze_two_tests
        505_the_maze_two.c
        505_the_maze_two.h
        505_the_maze_two_tests.c)

# Pulls in the priority queue and its include path (PUBLIC on the utils target).
target_link_libraries(maze_two_tests PRIVATE utils)
