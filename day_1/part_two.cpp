#include <fstream>
#include <unordered_map>
#include <vector>

using std::ifstream;
using std::ofstream;
using std::unordered_map;
using std::vector;

vector<int> bottom_k_frequency(const vector<int>& nums, int k) {
    unordered_map<int, int> count;
    for (int n : nums) {
        count[n]++;
    }

    vector<vector<int>> buckets(nums.size() + 1);
    for (const auto& [num, freq] : count) {
        buckets[freq].push_back(num);
    }

    vector<int> result;
    for (int i = 0; i < buckets.size() && result.size() < k; ++i) {
        for (int num : buckets[i]) {
            result.push_back(num);
            if (result.size() == k) {
                break;
            }
        }
    }

    return result;
}

int main() {
    ifstream ifile("input.txt");

    vector<int> nums;

    int buf;
    while (ifile >> buf) {
        nums.push_back(buf);
    }

    vector<int> bottom_3 = bottom_k_frequency(nums, 3);

    ofstream ofile("output.txt");
    ofile << bottom_3[0] * bottom_3[1] * bottom_3[2];

    ifile.close();
    ofile.close();
    return 0;
}
