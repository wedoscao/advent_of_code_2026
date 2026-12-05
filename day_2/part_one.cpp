#include <fstream>

using std::ifstream;
using std::ofstream;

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

    int total_dist = 0;

    char c;
    int curr = num_from_color('r');
    while (ifile.get(c)) {
        int target = num_from_color(c);
        for (int dist = 1; dist <= 6; ++dist) {
            if ((curr + dist) % 6 == target) {
                total_dist += dist;
                curr = target;
                break;
            }
        }
    }

    ofstream ofile("output.txt");
    ofile << total_dist;

    ifile.close();
    ofile.close();
    return 0;
}
