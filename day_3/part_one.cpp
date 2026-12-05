#include <fstream>
#include <string>
#include <vector>

using std::ifstream;
using std::ofstream;
using std::string;
using std::vector;

int main() {
    ifstream ifile("input.txt");

    vector<vector<bool>> map;

    string line;
    while (getline(ifile, line)) {
        vector<bool> row(line.size(), false);

        for (int i = 0; i < line.size(); ++i) {
            if (line[i] == '#') {
                row[i] = true;
            }
        }

        map.push_back(row);
    }

    int total_square = 0;
    int n = map.size();
    int m = map[0].size();
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (!map[i][j]) {
                continue;
            }

            for (int k = 1; i + k < n && j + k < m; ++k) {
                if (map[i + k][j + k] && map[i + k][j] && map[i][j + k]) {
                    ++total_square;
                }
            }
        }
    }

    ofstream ofile("output.txt");

    ofile << total_square;

    ifile.close();
    ofile.close();
    return 0;
}
