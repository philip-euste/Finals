// Group members and course sections: [member 1], [member 2], [member 3]
#include <fstream>
#include <iostream>

using namespace std;

const int rows = 10;
const int cols = 10;

bool read_map(ifstream& input, char map[rows][cols], int starting_cell[2], int ending_cell[2]);
int count_steps(const char map[rows][cols], const int starting_cell[2], const int ending_cell[2]);

int main() {
    ifstream input("map.txt");
    if (!input) {
        cout << "FILE ERROR\n";
        return 1;
    }

    int number_of_maps;
    if (!(input >> number_of_maps) || number_of_maps < 1) return 1;

    for (int map_number = 0; map_number < number_of_maps; map_number++) {
        char map[rows][cols];
        int starting_cell[2] = {-1, -1};
        int ending_cell[2] = {-1, -1};
        if (!read_map(input, map, starting_cell, ending_cell)) return 1;

        int step_count = count_steps(map, starting_cell, ending_cell);
        if (step_count >= 0) cout << "PATH FOUND\n";
        else cout << "NO PATH\n";
    }
    return 0;
}


// Each position stores the column at index 0 and the row at index 1.
bool read_map(ifstream& input, char map[rows][cols], int starting_cell[2], int ending_cell[2]) {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if (!(input >> map[row][col])) return false;
            if (map[row][col] == 'J') {
                starting_cell[0] = col;
                starting_cell[1] = row;
            } else if (map[row][col] == 'B') {
                ending_cell[0] = col;
                ending_cell[1] = row;
            }
        }
    }
    return starting_cell[0] >= 0 && ending_cell[0] >= 0;
}


int count_steps(const char map[rows][cols], const int starting_cell[2], const int ending_cell[2]) {
    const int possible_moves[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    int steps[rows][cols];
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            steps[row][col] = -1; // This cell has not been reached yet.
        }
    }

    // left points to the next position to check, right to the last one added.
    int to_be_explored_cells[rows * cols][2];
    int left = 0;
    int right = 0;
    to_be_explored_cells[right][0] = starting_cell[0];
    to_be_explored_cells[right][1] = starting_cell[1];
    steps[starting_cell[1]][starting_cell[0]] = 0;

    while (left <= right) {
        int current_col = to_be_explored_cells[left][0];
        int current_row = to_be_explored_cells[left][1];
        left++;
        if (current_col == ending_cell[0] && current_row == ending_cell[1]) return steps[current_row][current_col];

        for (int direction = 0; direction < 4; direction++) {
            int next_row = current_row + possible_moves[direction][0];
            int next_col = current_col + possible_moves[direction][1];

            if (next_row < 0 || next_row >= rows || next_col < 0 || next_col >= cols) continue;
            if (map[next_row][next_col] == '#' || steps[next_row][next_col] != -1) continue;

            steps[next_row][next_col] = steps[current_row][current_col] + 1;
            right++;
            to_be_explored_cells[right][0] = next_col;
            to_be_explored_cells[right][1] = next_row;
        }
    }
    return -1;
}