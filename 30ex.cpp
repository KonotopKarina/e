#include <iostream>
#include <stack>
#include <vector>
#include <string>
#include <cctype>
#include <stdexcept>
#include <windows.h>

using namespace std;

int priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

vector<string> infixToPostfix(const string& expr) {
    vector<string> output;
    stack<char> ops;

    for (size_t i = 0; i < expr.size(); i++) {
        char c = expr[i];

        if (isspace(c))
            continue;

        if (isdigit(c)) {
            string num;
            while (i < expr.size() && isdigit(expr[i])) {
                num += expr[i];
                i++;
            }
            i--;
            output.push_back(num);
        }
        else if (c == '(') {
            ops.push(c);
        }
        else if (c == ')') {
            while (!ops.empty() && ops.top() != '(') {
                output.push_back(string(1, ops.top()));
                ops.pop();
            }

            if (!ops.empty())
                ops.pop();
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            while (!ops.empty() &&
                priority(ops.top()) >= priority(c)) {

                output.push_back(string(1, ops.top()));
                ops.pop();
            }

            ops.push(c);
        }
        else {
            throw runtime_error("Помилка. введено недопустимий символ");
        }
    }

    while (!ops.empty()) {
        output.push_back(string(1, ops.top()));
        ops.pop();
    }

    return output;
}

double evaluatePostfix(const vector<string>& postfix) {
    stack<double> st;

    for (const string& token : postfix) {

        if (isdigit(token[0])) {
            st.push(stod(token));
        }
        else {
            double b = st.top(); st.pop();
            double a = st.top(); st.pop();

            switch (token[0]) {
            case '+': st.push(a + b); break;
            case '-': st.push(a - b); break;
            case '*': st.push(a * b); break;
            case '/':
                if (b == 0)
                    throw runtime_error("Ділення на нуль");
                st.push(a / b);
                break;
            }
        }
    }

    return st.top();
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    string expr;

    cout << "Введіть вираз: ";
    getline(cin, expr);

    if (expr.empty()) {
        cout << "Помилка. порожній вираз" << endl;
        return 1;
    }

    for (char c : expr) {
        if (!isdigit(c) &&
            c != '+' &&
            c != '-' &&
            c != '*' &&
            c != '/' &&
            c != '(' &&
            c != ')' &&
            !isspace(c))
        {
            cout << "Помилка. можна вводити тільки цифри та оператори + - * / ()" << endl;
            return 1;
        }
    }

    try {
        vector<string> postfix = infixToPostfix(expr);

        cout << "Постфіксний запис: ";
        for (const string& token : postfix)
            cout << token << " ";
        cout << endl;

        double result = evaluatePostfix(postfix);

        cout << "Результат: " << result << endl;
    }
    catch (exception& e) {
        cout << "Помилка: " << e.what() << endl;
    }

    return 0;
}
