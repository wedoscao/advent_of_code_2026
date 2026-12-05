#include <fstream>
#include <string>

using std::ifstream;
using std::ofstream;
using std::string;

int main() {
    ifstream ifile("input.txt");

    long long total = 0;
    string line;
    while (getline(ifile, line)) {
        for (long long l = 1; l <= line.size(); ++l) {
            bool approved = true;
            for (int i = 0; i < line.size(); ++i) {
                if (line[i] == '?') {
                    continue;
                }

                for (int j = i + l; j < line.size(); j += l) {
                    if (line[j] != '?' && line[i] != line[j]) {
                        approved = false;
                        break;
                    }
                }

                if (!approved) {
                    break;
                }
            }

            if (approved) {
                total += l;
                break;
            }
        }
    }

    ofstream ofile("output.txt");

    ofile << total;

    ifile.close();
    ofile.close();
    return 0;
}
