#include <algorithm>
#include <array>
#include <fstream>
#include <functional>
#include <string>
#include <vector>

using std::array;
using std::ifstream;
using std::ofstream;
using std::pair;
using std::string;
using std::vector;

using Coord = pair<int, int>;

long long squared_distance(const Coord& a, const Coord& b) {
    int x = a.first - b.first;
    int y = a.second - b.second;
    return x * x + y * y;
}

int main() {
    ifstream ifile("input.txt");

    vector<Coord> coords;

    {
        string line;
        int row = 0;
        while (getline(ifile, line)) {
            for (int col = 0; col < line.size(); ++col) {
                if (line[col] == '#') {
                    coords.push_back({row, col});
                }
            }
            ++row;
        }
    }

    int total_square = 0;

    int n = coords.size();

    array<long long, 6> squared_distances;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            for (int h = j + 1; h < n; ++h) {
                for (int k = h + 1; k < n; ++k) {
                    const Coord& a = coords[i];
                    const Coord& b = coords[j];
                    const Coord& c = coords[h];
                    const Coord& d = coords[k];

                    squared_distances[0] = squared_distance(a, b);
                    squared_distances[1] = squared_distance(a, c);
                    squared_distances[2] = squared_distance(a, d);
                    squared_distances[3] = squared_distance(b, c);
                    squared_distances[4] = squared_distance(b, d);
                    squared_distances[5] = squared_distance(c, d);

                    std::sort(squared_distances.begin(), squared_distances.end(), std::greater<long long>());

                    if (squared_distances[0] != squared_distances[1] ||
                        squared_distances[0] != 2 * squared_distances[2]) {
                        continue;
                    }

                    if (squared_distances[2] != squared_distances[3]) {
                        continue;
                    }

                    if (squared_distances[2] != squared_distances[4]) {
                        continue;
                    }

                    if (squared_distances[2] != squared_distances[5]) {
                        continue;
                    }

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
