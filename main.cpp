#include <iostream>
#include <string>
using namespace std;

class Stack {
private:
    char arr[100];
    int topIndex;

public:
    Stack() {
        topIndex = -1;
    }

    void push(char value) {
        if (topIndex < 99) {
            arr[++topIndex] = value;
        }
    }

    char pop() {
        if (!isEmpty()) {
            return arr[topIndex--];
        }
        return '\0';
    }

    char peek() {
        if (!isEmpty()) {
            return arr[topIndex];
        }
        return '\0';
    }

    bool isEmpty() {
        return topIndex == -1;
    }


    int precedence(char op) {
        if (op == '^')
            return 3;
        else if (op == '*' || op == '/')
            return 2;
        else if (op == '+' || op == '-')
            return 1;

        return 0;
    }


    string infixToPostfix(string infix) {
        Stack operators;
        string postfix = "";

        for (int i = 0; i < infix.length(); i++) {
            char ch = infix[i];

            if (ch == ' ')
                continue;

            if ((ch >= 'a' && ch <= 'z') ||
                (ch >= 'A' && ch <= 'Z') ||
                (ch >= '0' && ch <= '9')) {

                postfix += ch;
            }

            else if (ch == '(') {
                operators.push(ch);
            }

            else if (ch == ')') {
                while (!operators.isEmpty() &&
                    operators.peek() != '(') {

                    postfix += operators.pop();
                }

                if (!operators.isEmpty())
                    operators.pop();
            }


            else {
                while (!operators.isEmpty() &&
                    operators.peek() != '(' &&
                    (precedence(operators.peek()) >
                        precedence(ch) ||
                        (precedence(operators.peek()) ==
                            precedence(ch) && ch != '^'))) {

                    postfix += operators.pop();
                }

                operators.push(ch);
            }
        }


        while (!operators.isEmpty()) {
            postfix += operators.pop();
        }

        return postfix;
    }
};

int main() {
    Stack s;

    string expression;

    cout << "Enter Infix Expression: ";
    getline(cin, expression);

    cout << "Postfix Expression: "
        << s.infixToPostfix(expression) << endl;

    return 0;
}
