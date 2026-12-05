#include <fstream>
#include <string>

using std::ifstream;
using std::ofstream;
using std::string;

int main() {
    ifstream ifile("input.txt");

    long long min_ins = 0;
    string bar_code = "";
    {
        string line;
        while (getline(ifile, line)) {
            bar_code += line;
        }
    }

    for (long long l = 1; l <= bar_code.size(); ++l) {
        bool approved = true;
        for (int i = 0; i < bar_code.size(); ++i) {
            if (bar_code[i] == '?') {
                continue;
            }

            for (int j = i + l; j < bar_code.size(); j += l) {
                if (bar_code[j] != '?' && bar_code[i] != bar_code[j]) {
                    approved = false;
                    break;
                }
            }

            if (!approved) {
                break;
            }
        }

        if (approved) {
            min_ins += l;
            break;
        }
    }

    ofstream ofile("output.txt");

    ofile << min_ins;

    ifile.close();
    ofile.close();
    return 0;
}
