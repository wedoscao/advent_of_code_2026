#include <fstream>
#include <unordered_map>

using std::ifstream;
using std::ofstream;
using std::unordered_map;

int num_from_color(char c) {
    int result = -1;

    switch (c) {
    case 'r':
        result = 0;
        break;
    case 'o':
        result = 1;
        break;
    case 'y':
        result = 2;
        break;
    case 'g':
        result = 3;
        break;
    case 'b':
        result = 4;
        break;
    case 'v':
        result = 5;
        break;
    default:
        break;
    }

    return result;
}

int main() {
    ifstream ifile("input.txt");

    unordered_map<int, int> count;

    char c;
    int size = 0;
    while (ifile.get(c)) {
        if (c == '\n' || c == ' ') {
            continue;
        }
        ++count[num_from_color(c)];
        ++size;
    }

    int total_dist = 0;

    int curr = num_from_color('r');
    int step = 0;

    while (step < size) {
        if (count[curr] == 0) {
            curr = (curr + 5) % 6;
            --total_dist;
            continue;
        }

        total_dist += 6;
        --count[curr];
        ++step;
    }

    ofstream ofile("output.txt");
    ofile << total_dist;

    ifile.close();
    ofile.close();
    return 0;
}
