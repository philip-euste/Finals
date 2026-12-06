
#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ifstream fin("map.txt");

    if (!fin) {
        cout << "Cannot open File" << endl;
        return 1;
    }

    //how many maps
    int testMaps;

    if (!(fin >> testMaps) || testMaps <= 0) {
        cout << "Invalid Map" << endl;
        return 1;
    }

    //test each map
    for (int test = 0; test < testMaps; test++) {

        //map and visited cells array declaration
        char map[10][10];
        bool visited[10][10] = {false};

        int startRow, startCol; //where J is
        int bearRow, bearCol; //where B is

        int countJ = 0; //counts J and B
        int countB = 0;

        // Read the map
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {

                if (!(fin >> map[i][j])) {
                    cout << "Invalid Map" << endl;
                    return 1;
                }

                if (map[i][j] == 'J') {
                    startRow = i;
                    startCol = j;
                    countJ++;
                }

                if (map[i][j] == 'B') {
                    bearRow = i;
                    bearCol = j;
                    countB++;
                }
            }
        }

        //Validate J and B if only one
        if (countJ != 1 || countB != 1) {
            cout << "Invalid Map" << endl;
            return 1;
        }

        // Possible movements: Up, Down, Left, Right
        int moves[4][2] = {
            {-1, 0}, //UP
            {1, 0}, //DOWN
            {0, -1}, //RIGHT
            {0, 1} //LEFT
        };

        //Queue using arrays for visited cells
        int queue[100][2];
        int first = 0;
        int next = 0;

        // Add Start to queue
        queue[next][0] = startRow;
        queue[next][1] = startCol;
        next++;

        visited[startRow][startCol] = true;

        bool found = false;

        //BFS
        while (first < next) {

            int row = queue[first][0];
            int col = queue[first][1];
            first++;

            // Check if Bear is found
            if (row == bearRow && col == bearCol) {
                found = true;
                break;
            }

            // Explore four directions
            for (int i = 0; i < 4; i++) {

                int newRow = row + moves[i][0];
                int newCol = col + moves[i][1];

                // Check boundaries, obstacles, and visited positions
                if (newRow >= 0 && newRow < 10 &&
                    newCol >= 0 && newCol < 10 &&
                    map[newRow][newCol] != '#' &&
                    !visited[newRow][newCol]) {

                    visited[newRow][newCol] = true;

                    // Add to queue
                    queue[next][0] = newRow;
                    queue[next][1] = newCol;
                    next++;
                }
            }
        }

        // Display result for current map
        cout << (found ? "PATH FOUND" : "NO PATH") << endl;
    }

    fin.close();

    return 0;
}
