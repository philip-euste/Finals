/*
 * CSDC101 - Bear Hunt: Juan's Forest Rescue
 * Group identifier: [Group identifier]
 * Member 1: [Full name] - [Course section]
 * Member 2: [Full name] - [Course section]
 * Member 3: [Full name] - [Course section]
 */

#include <iostream>
#include <fstream>

using namespace std;

const int SIZE = 10;

// main calls this function to count the fewest moves from one start to B.
int fewestMoves(char map[SIZE][SIZE], int startRow, int startCol, int bearRow, int bearCol) {
    // A coordinate of -1 means the reader never found that symbol on the map.
    if (startRow == -1 || startCol == -1 || bearRow == -1 || bearCol == -1) return -1;
    
    // Keep the trail symbols in map. Use a separate table to record move counts.
    // Each search starts fresh: -1 means we have not reached that cell yet.
    int distance[SIZE][SIZE];
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            distance[row][col] = -1;
        }
    }
    // We are already standing on the starting cell, so it takes zero moves.
    distance[startRow][startCol] = 0;

    // Read the two arrays together: up, down, left, right.
    // For example, direction 0 adds -1 to the row and 0 to the column (up).
    int rowChange[4] = {-1, 1, 0, 0};
    int colChange[4] = {0, 0, -1, 1};
    int step = 0;
    // Start the first scan. After that, keep going only if a scan found a new cell.
    bool addedCell = true;

    while (distance[bearRow][bearCol] == -1 && addedCell) {
        addedCell = false;
        for (int row = 0; row < SIZE; row++) {
            for (int col = 0; col < SIZE; col++) {
                // On a trail J . B, scan 0 labels the dot 1. Scan 1 labels B 2.
                // Checking == step makes each new label wait until the next scan.
                if (distance[row][col] == step) {
                    for (int direction = 0; direction < 4; direction++) {
                        int nextRow = row + rowChange[direction];
                        int nextCol = col + colChange[direction];
                        // Check both coordinates before using them as array indexes.
                        if (nextRow >= 0 && nextRow < SIZE &&
                            nextCol >= 0 && nextCol < SIZE) {
                            // Skip walls and previously reached cells.
                            if (map[nextRow][nextCol] != '#' &&
                                distance[nextRow][nextCol] == -1) {
                                // One more move reaches this neighbor. Since we try
                                // shorter routes first, this first count is its minimum.
                                distance[nextRow][nextCol] = step + 1;
                                addedCell = true;
                            }
                        }
                    }
                }
            }
        }
        step++;
    }

    // If a whole scan added nothing while B was still -1, no trail reaches B.
    return distance[bearRow][bearCol];
}

// Execution starts here. Read one map, search it, and print its result.
int main() {
    // Look for map.txt in the folder where the program runs.
    ifstream input("map.txt");
    if (!input) {
        cout << "FILE ERROR\n";
        return 1;
    }

    // The first number tells us how many 10-by-10 maps to read.
    int mapCount;
    if (!(input >> mapCount)) {
        return 0;
    }

    for (int mapNumber = 0; mapNumber < mapCount; mapNumber++) {
        // Save positions for this map as (row, column). Start each one at -1.
        char map[SIZE][SIZE];
        int juanRow = -1;
        int juanCol = -1;
        int bearRow = -1;
        int bearCol = -1;

        // Read across each row. >> skips spaces and line breaks between symbols.
        for (int row = 0; row < SIZE; row++) {
            for (int col = 0; col < SIZE; col++) {
                if (!(input >> map[row][col])) {
                    return 0;
                }
                // Remember where J and B appear so we can pass their positions to the search.
                if (map[row][col] == 'J') {
                    juanRow = row;
                    juanCol = col;
                } else if (map[row][col] == 'B') {
                    bearRow = row;
                    bearCol = col;
                }
            }
        }

        // The core question is just whether a route exists. Any count of 0 or more
        // means the search reached B. A result of -1 means it could not.
        int moves = fewestMoves(map, juanRow, juanCol, bearRow, bearCol);
        if (moves == -1) {
            cout << "NO PATH\n";
        } else {
            cout << "PATH FOUND\n";
        }
    }

    input.close();
    return 0;
}
