/*
 * CSDC101 Final Project - Individual Bonus
 * Option G: Draw the Rescue Route
 * Student: Mark Philip N. Euste
 * Section: 1-BS Computer Science ZC11
 */
#include <fstream>
#include <iostream>

using namespace std;

const int rows = 10;
const int cols = 10;

bool read_map(ifstream& fin, char map[rows][cols], int& juan_row, int& juan_col, int& bear_row, int& bear_col);
int find_steps_to_bear(char map[rows][cols], int juan_row, int juan_col, int bear_row, int bear_col);

int main() {
    ifstream fin("map.txt");

    if (!fin) {
        cout << "FILE ERROR\n";
        return 1;
    }

    int number_of_maps;

    if (!(fin >> number_of_maps) || number_of_maps < 1) return 1;

    for (int map_number = 0; map_number < number_of_maps; map_number++) {
        char map[rows][cols];
        int juan_row = -1, juan_col = -1, bear_row = -1, bear_col = -1;

        if (!read_map(fin, map, juan_row, juan_col, bear_row, bear_col)) return 1;

        int step_count = find_steps_to_bear(map, juan_row, juan_col, bear_row, bear_col);

        if (step_count >= 0) {
            cout << "PATH FOUND | MOVES " << step_count << "\n";
            for (int row = 0; row < rows; row++) {
                for (int col = 0; col < cols; col++) {
                    cout << map[row][col];
                }
            cout << "\n";
            }
            cout << "\n";
        }
        else cout << "NO PATH\n\n";
    }

    fin.close();
    return 0;
}

bool read_map(ifstream& fin, char map[rows][cols], int& juan_row, int& juan_col, int& bear_row, int& bear_col) {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if (!(fin >> map[row][col])) return false;

            if (map[row][col] == 'J') {
                juan_row = row;
                juan_col = col;
            } else if (map[row][col] == 'B') {
                bear_row = row;
                bear_col = col;
            }
        }
    }

    return juan_row >= 0 && bear_row >= 0;
}

int find_steps_to_bear(char map[rows][cols], int juan_row, int juan_col, int bear_row, int bear_col) {
    const int possible_moves[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    int steps_from_start[rows][cols];

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            steps_from_start[row][col] = -1;
        }
    }

    int to_be_explored_cells[rows * cols][2];
    int next_to_check = 0, last_added = 0;

    to_be_explored_cells[last_added][0] = juan_row;
    to_be_explored_cells[last_added][1] = juan_col;
    steps_from_start[juan_row][juan_col] = 0;

    while (next_to_check <= last_added) {
        int current_row = to_be_explored_cells[next_to_check][0];
        int current_col = to_be_explored_cells[next_to_check][1];
        next_to_check++;

        if (current_row == bear_row && current_col == bear_col) {
            while (steps_from_start[current_row][current_col] > 0) {
                int current_distance = steps_from_start[current_row][current_col];

                if (map[current_row][current_col] != 'J' && map[current_row][current_col] != 'B') { 
                    map[current_row][current_col] = '*';
                }

                for (int direction = 0; direction < 4; direction++) {
                    int next_row = current_row + possible_moves[direction][0];
                    int next_col = current_col + possible_moves[direction][1];

                    if (next_row < 0 || next_row >= rows || next_col < 0 || next_col >= cols) continue;

                    if (steps_from_start[next_row][next_col] == current_distance - 1) {
                        current_row = next_row;
                        current_col = next_col;
                        break;
                    }
                }
            }
        return steps_from_start[bear_row][bear_col];
        }
        for (int direction = 0; direction < 4; direction++) {
            int next_row = current_row + possible_moves[direction][0];
            int next_col = current_col + possible_moves[direction][1];

            if (next_row < 0 || next_row >= rows) continue;
            if (next_col < 0 || next_col >= cols) continue;
            if (map[next_row][next_col] == '#') continue;
            if (steps_from_start[next_row][next_col] != -1) continue;

            steps_from_start[next_row][next_col] = steps_from_start[current_row][current_col] + 1;
            last_added++;
            to_be_explored_cells[last_added][0] = next_row;
            to_be_explored_cells[last_added][1] = next_col;
        }
    }

    return -1;
}