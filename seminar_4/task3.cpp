#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main() {
    string text;
    getline(cin, text);

    stack<char> brackets;
    stack<int> positions;

    for (int i = 0; i < static_cast<int>(text.size()); i++) {
        char c = text[i];

        if (c == '(' || c == '[' || c == '{') {
            brackets.push(c);
            positions.push(i + 1);
        } else if (c == ')' || c == ']' || c == '}') {
            if (brackets.empty()) {
                cout << i + 1 << endl;
                return 0;
            }

            char opening = brackets.top();

            bool match =
                (opening == '(' && c == ')') ||
                (opening == '[' && c == ']') ||
                (opening == '{' && c == '}');

            if (!match) {
                cout << i + 1 << endl;
                return 0;
            }

            brackets.pop();
            positions.pop();
        }
    }

    if (brackets.empty()) {
        cout << "Success" << endl;
    } else {
        while (positions.size() > 1) {
            positions.pop();
        }

        cout << positions.top() << endl;
    }

    return 0;
}   