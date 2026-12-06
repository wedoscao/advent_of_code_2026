#include <cctype>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using std::ifstream;
using std::ofstream;
using std::set;
using std::string;
using std::vector;

static const long long MAX_DISPLAY = 9999;

struct Button {
    enum Kind { APPEND, MULTIPLY, DIVIDE, REPLACE, OCTAL, BACKSPACE } kind;
    long long a = 0;
    long long b = 0;
};

static Button make_append(long long digit) {
    Button btn;
    btn.kind = Button::APPEND;
    btn.a = digit;
    return btn;
}

static Button make_multiply(long long factor) {
    Button btn;
    btn.kind = Button::MULTIPLY;
    btn.a = factor;
    return btn;
}

static Button make_divide(long long divisor) {
    Button btn;
    btn.kind = Button::DIVIDE;
    btn.a = divisor;
    return btn;
}

static Button make_replace(long long from, long long to) {
    Button btn;
    btn.kind = Button::REPLACE;
    btn.a = from;
    btn.b = to;
    return btn;
}

static Button make_octal() {
    Button btn;
    btn.kind = Button::OCTAL;
    return btn;
}

static Button make_backspace() {
    Button btn;
    btn.kind = Button::BACKSPACE;
    return btn;
}

static vector<Button> parse_buttons(const string& line) {
    vector<Button> buttons;

    std::istringstream stream(line);
    string token;
    while (stream >> token) {
        string content = token;
        if (content.size() >= 2 && content.front() == '[' && content.back() == ']') {
            content = content.substr(1, content.size() - 2);
        }

        if (content == "oct") {
            buttons.push_back(make_octal());
        } else if (content == "bksp") {
            buttons.push_back(make_backspace());
        } else if (!content.empty() && content[0] == '*') {
            buttons.push_back(make_multiply(std::stoll(content.substr(1))));
        } else if (!content.empty() && content[0] == '/') {
            buttons.push_back(make_divide(std::stoll(content.substr(1))));
        } else if (content.find("->") != string::npos) {
            size_t arrow = content.find("->");
            long long from = std::stoll(content.substr(0, arrow));
            long long to = std::stoll(content.substr(arrow + 2));
            buttons.push_back(make_replace(from, to));
        } else if (!content.empty() && std::isdigit(static_cast<unsigned char>(content[0]))) {
            buttons.push_back(make_append(std::stoll(content)));
        }
    }

    return buttons;
}

static long long apply_button(long long value, const Button& button) {
    long long result = value;

    switch (button.kind) {
    case Button::APPEND:
        result = value == 0 ? button.a : std::stoll(std::to_string(value) + std::to_string(button.a));
        break;

    case Button::MULTIPLY:
        result = value * button.a;
        break;

    case Button::DIVIDE:
        result = value / button.a;
        break;

    case Button::REPLACE: {
        string s = std::to_string(value);
        const string from = std::to_string(button.a);
        const string to = std::to_string(button.b);
        size_t pos = 0;
        while ((pos = s.find(from, pos)) != string::npos) {
            s.replace(pos, from.size(), to);
            pos += to.size();
        }
        result = std::stoll(s);
        break;
    }

    case Button::OCTAL: {
        if (value == 0) {
            result = 0;
            break;
        }
        string digits;
        long long x = value;
        while (x != 0) {
            digits.push_back(static_cast<char>('0' + (x % 8)));
            x /= 8;
        }
        string decimal(digits.rbegin(), digits.rend());
        result = std::stoll(decimal);
        break;
    }

    case Button::BACKSPACE:
        result = value / 10;
        break;
    }

    if (result > MAX_DISPLAY) {
        return value;
    }
    return result;
}

static long long reachable_sum(const vector<Button>& buttons, size_t* distinct_count) {
    set<long long> all;
    set<long long> frontier;

    all.insert(0);
    frontier.insert(0);

    while (!frontier.empty()) {
        set<long long> next;
        for (long long value : frontier) {
            for (const Button& button : buttons) {
                long long result = apply_button(value, button);
                if (all.insert(result).second) {
                    next.insert(result);
                }
            }
        }
        frontier = std::move(next);
    }

    long long total = 0;
    for (long long value : all) {
        total += value;
    }

    if (distinct_count != nullptr) {
        *distinct_count = all.size();
    }
    return total;
}

int main() {
    ifstream ifile("input.txt");

    string line;
    std::getline(ifile, line);

    vector<Button> buttons = parse_buttons(line);
    ifile.close();

    size_t count = 0;
    const long long total = reachable_sum(buttons, &count);

    ofstream ofile("output.txt");
    ofile << total;
    ofile.close();

    return 0;
}
