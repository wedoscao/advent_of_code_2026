#include <cctype>
#include <fstream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using std::ifstream;
using std::ofstream;
using std::set;
using std::string;
using std::vector;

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
    switch (button.kind) {
    case Button::APPEND:
        return value == 0 ? button.a : value * 10 + button.a;

    case Button::MULTIPLY:
        return value * button.a;

    case Button::DIVIDE:
        return value / button.a;

    case Button::REPLACE: {
        string s = std::to_string(value);
        char from = static_cast<char>('0' + button.a);
        char to = static_cast<char>('0' + button.b);
        for (char& c : s) {
            if (c == from) {
                c = to;
            }
        }
        return std::stoll(s);
    }

    case Button::OCTAL: {
        if (value == 0) {
            return 0;
        }
        string digits;
        long long x = value;
        while (x != 0) {
            digits.push_back(static_cast<char>('0' + (x % 8)));
            x /= 8;
        }
        string decimal;
        for (auto it = digits.rbegin(); it != digits.rend(); ++it) {
            decimal.push_back(*it);
        }
        return std::stoll(decimal);
    }

    case Button::BACKSPACE:
        return value / 10;
    }

    return value;
}

int main() {
    ifstream ifile("input.txt");

    string line;
    std::getline(ifile, line);

    vector<Button> buttons = parse_buttons(line);
    ifile.close();

    set<long long> all;
    set<long long> frontier;
    all.insert(0);
    frontier.insert(0);

    for (int press = 0; press < 3; ++press) {
        set<long long> next;
        for (long long value : frontier) {
            for (const Button& button : buttons) {
                long long result = apply_button(value, button);
                all.insert(result);
                next.insert(result);
            }
        }
        frontier = std::move(next);
    }

    long long total = 0;
    for (long long value : all) {
        total += value;
    }

    ofstream ofile("output.txt");
    ofile << total;
    ofile.close();

    return 0;
}
