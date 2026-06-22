
#include <stdlib.h>
#include <limits.h>

#include "priority_queue.h"

/*
 * We use Dijkstra's algorithm to find the shortest distance from start to destination through the input maze.
 * We use a 2d array to store the minimum distance found to each location in the maze, initialized to INT_MAX.
 *
 * Dijkstra's algorithm uses a BFS-style search, starting from a single location, calculating the distance to all
 * other locations in the graph. We use a min-heap to check locations based on their distance from the starting
 * point, checking the closest point first.
 *
 * The ball rolls in a stright line until it hits a wall and stops, so these natural stopping locations are the only
 * reachable locations in our graph. We initialize our min-heap with the starting location and a weight of zero.
 * For each location in queue, we check if it's valid, i.e, the distance we stored to get there is still the minimum
 * known distance to that location, and then try rolling the ball up, down, left and right, until it hits a wall. If
 * the distance to reach that location is shorter than our known minimum, we add it to our min-heap.
 *
 * When the min-heap is empty, we have found the shortest path to every square in the maze, so we check the distance
 * to the destination and return it, unless it was unreachable, in which case we return -1.
 *
 * Future improvements
 * - Remove min_distances array. Store the min distances as negative values in the maze array itself.
 */

typedef struct {
    int x;
    int y;
} point_t;

void roll_ball(int** maze, int maze_size, int col_size, int *weight, int *x, int *y, int dx, int dy) {
    while (*x + dx >= 0 && *x + dx < maze_size && *y + dy >= 0 && *y + dy < col_size && maze[*x + dx][*y + dy] == 0) {
            *x += dx;
            *y += dy;
            *weight += 1;
    }
}

int **create_min_distances(int maze_size, int col_size) {
    int **min_distances = malloc(sizeof(*min_distances) * maze_size);
    if (min_distances == NULL) return NULL;
    for (int i = 0; i < maze_size; i++) {
        min_distances[i] = malloc(sizeof(**min_distances) * col_size);
        if (min_distances[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(min_distances[j]);
            }
            free(min_distances);
            return NULL;
        }
        for (int j = 0; j < col_size; j++) {
            min_distances[i][j] = INT_MAX;
        }
    }
    return min_distances;
}

void free_min_distances(int **min_distances, int maze_size) {
    for (int i = 0; i < maze_size; i++) {
        free(min_distances[i]);
    }
    free(min_distances);
}

int shortest_distance(int** maze, int maze_size, int* maze_col_size, int* start, int startSize, int* destination, int destinationSize) {
    int **min_distances = create_min_distances(maze_size, maze_col_size[0]);
    if (min_distances == NULL) return -1;
    min_distances[start[0]][start[1]] = 0;

    int max_nodes = maze_size * maze_col_size[0];

    priority_queue_t *pq = pq_create(max_nodes, sizeof(point_t));
    if (pq == NULL) {
        free_min_distances(min_distances, maze_size);
        return -1;
    }
    point_t starting_point = {start[0], start[1]};
    pq_push(pq, 0, &starting_point);

    while (pq->size > 0) {
        int min_node_weight;
        point_t min_node_point;
        bool node_found = pq_pop(pq, &min_node_weight, &min_node_point);
        if (!node_found) break;

        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        // if our node weight is larger than the min we've found for this node, we know our node is stale and can be ignored
        if (min_node_weight > min_distances[min_node_point.x][min_node_point.y]) continue;
        for (int i = 0; i < 4; i++) {
            int next_x = min_node_point.x;
            int next_y = min_node_point.y;
            int next_weight = min_node_weight;
            roll_ball(maze, maze_size, maze_col_size[0], &next_weight, &next_x, &next_y, dirs[i][0], dirs[i][1]);
            if (next_weight > min_node_weight && next_weight < min_distances[next_x][next_y]) {
                min_distances[next_x][next_y] = next_weight;
                point_t next_point = {next_x, next_y};
                pq_push(pq, next_weight, &next_point);
            }
        }
    }
    int result = min_distances[destination[0]][destination[1]];
    pq_free(pq);
    free_min_distances(min_distances, maze_size);
    return result == INT_MAX ? -1 : result;
}