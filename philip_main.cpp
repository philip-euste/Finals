
#include <iostream>
#include <fstream>


int main() {
    std::ifstream fin("map.txt");
    if (!fin) {
        std::cout << "FILE ERROR";
        return 1;
    }

    int number_of_maps;
    fin >> number_of_maps;

    const int rows = 10, cols = 10;
    int possible_moves[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}}; // up, right, down, left
    bool valid_map = true;

    // turn to function
    for (int map_number = 0; map_number < number_of_maps; map_number++) {
        char twoD_map[rows][cols];
        int to_be_explored_cells[rows*cols][2];
        bool visited[rows][cols] = {};

        int starting_cell[2] = {};
        int ending_cell[2] = {};

        int bear_found = false, juan_found = false;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                fin >> twoD_map[r][c];

                if (twoD_map[r][c] == 'J') {
                    starting_cell[0] = c;
                    starting_cell[1] = r;
                    juan_found = true;
                }
                else if (twoD_map[r][c] == 'B') {
                    ending_cell[0] = c;
                    ending_cell[1] = r;
                    bear_found = true;
                }

                // std::cout << twoD_map[r][c] << " ";
            }
            //std::cout << '\n';
        }

        // add bear, juan check
        if (!(bear_found) || !(juan_found)) {
            valid_map = false;
            std::cout << "Invalid map";
            break;
        }


        int left = 0, right = 0;
        bool path_found = false;

        to_be_explored_cells[right][0] = starting_cell[0];
        to_be_explored_cells[right][1] = starting_cell[1];

        visited[starting_cell[1]][starting_cell[0]] = true;

        // bfs
        while (left <= right) {
            int current_col = to_be_explored_cells[left][0];
            int current_row = to_be_explored_cells[left][1];
            left++;

            if (current_col == ending_cell[0] && current_row == ending_cell[1]) {
                path_found = true;
                break;
            }

            // see moves
            for (int i = 0; i < 4; i++) {
                int next_row = current_row + possible_moves[i][0]; // 0
                int next_col = current_col + possible_moves[i][1]; // -1

                if (next_row < 0 || next_row >= rows || next_col < 0 || next_col >= cols) continue;
                if (twoD_map[next_row][next_col] == '#' || visited[next_row][next_col]) continue;
                visited[next_row][next_col] = true;

                right++;
                to_be_explored_cells[right][0] = next_col;
                to_be_explored_cells[right][1] = next_row;
            }
        }

        
        if (path_found) std::cout << "PATH FOUND\n";
        else std::cout << "NO PATH\n";
    }

    fin.close();

    return 0;
}
