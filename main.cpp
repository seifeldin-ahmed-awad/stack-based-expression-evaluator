//###########################################EL Hoot##########################################
#include <iostream>
#include <string>
#include <stack>
#include <cmath>


using namespace std;

class CheckParentheses {
public:

    bool pair(char open, char close) {
        if (open == '(' && close == ')') {
            return true;
        }else {
            return false;
        }
    }

    bool balanced(string exp) {
        stack<char> open_brackets;

        for (int i = 0; i < exp.length(); i++) {
            if (exp[i] == '('){
                open_brackets.push(exp[i]);
            }
            else if (exp[i] == ')') {
                if (open_brackets.empty()) {
                    return false;
                }
                else if (!pair(open_brackets.top(), exp[i])) {
                    return false;
                }else {
                    open_brackets.pop();
                }
            }
        }

        if (open_brackets.empty()) {
            return true;
        }else {
            return false;
        }
    }
};

class InfixToPostfix{
public:
    stack<char> stk;
    string postfix = "";

    int priority(char c) {
        if (c == '+' || c == '-') {
            return 1;
        }
        else if (c == '*' || c == '/') {
            return 2;
        }
        else if (c == '^') {
            return 3;
        }
        else {
            return 0;
        }
    }

    string infToPost(string exp) {
        for (int i = 0; i < exp.length(); i++) {
            if (exp[i] == ' ') {
                continue;
            }

            if (isdigit(exp[i])) {
                while (exp.length() && isdigit(exp[i])) {
                    postfix += exp[i];
                    i++;
                }
                postfix += ' ';
                i--;
            }
            else if (exp[i] == '(') {
                stk.push('(');
            }
            else if (exp[i] == ')') {
                while (stk.top() != '(') {
                    postfix += stk.top();
                    stk.pop();
                }
                stk.pop();
            }
            else {
                while (!stk.empty() && (priority(exp[i]) < priority(stk.top()) || (priority(exp[i]) == priority(stk.top()) && exp[i] != '^'))) {
                    postfix += stk.top();
                    stk.pop();
                }
                stk.push(exp[i]);

            }
        }
        while (!stk.empty()) {
            postfix += stk.top();
            postfix += ' ';
            stk.pop();
        }
        return postfix;
    }
};
class InfixToPrefix{
public:

    stack<char> stk;
    string prefix = "";

    int priority(char c) {
        if (c == '+' || c == '-') {
            return 1;
        }
        else if (c == '*' || c == '/') {
            return 2;
        }
        else if (c == '^') {
            return 3;
        }
        else {
            return 0;
        }
    }

    string infToPre(string exp) {
        for (int i = exp.length() - 1; i >= 0; i--) {
            if (exp[i] == ' ') {
                continue;
            }

            if (isdigit(exp[i])) {
                string temp = "";
                while (i >= 0 && isdigit(exp[i])) {
                    temp += exp[i];
                    i--;
                }
                prefix += temp;
                prefix += ' ';
                i++;
            }
            else if (exp[i] == ')') {
                stk.push(')');
            }
            else if (exp[i] == '(') {
                while (stk.top() != ')') {
                    prefix += stk.top();
                    stk.pop();
                }
                stk.pop();
            }
            else {
                while (!stk.empty() && (priority(exp[i]) < priority(stk.top()) || (priority(exp[i]) == priority(stk.top()) && exp[i] != '^'))) {
                    prefix += stk.top();
                    stk.pop();
                }
                stk.push(exp[i]);
            }
        }
        while (!stk.empty()) {
            prefix += stk.top();
            prefix += ' ';
            stk.pop();
        }
        string result(prefix.rbegin(), prefix.rend());
        return result;
    }
};

class PostfixEvaluation{
public:

    double calculate(double num1, double num2, char op) {
        switch (op) {
            case '+':
                return num1 + num2;
                break;
            case '-':
                return num1 - num2;
                break;
            case '*':
                return num1 * num2;
                break;
            case '/':
                if (num2 == 0)
                    return 0;
                else
                    return num1 / num2;
                break;
            case '^':
                return pow(num1, num2);
                break;
            default:
                return 0;
        }
    }

    double postfixEvaluate(string exp) {
        stack<double> stk;

        for (int i = 0; i < exp.length(); i++) {
            if (exp[i] == ' ') {
                continue;
            }

            if (isdigit(exp[i])) {
                string temp = "";
                while (exp.length() && isdigit(exp[i])) {
                    temp += exp[i];
                    i++;
                }
                stk.push(stod(temp));
                i--;
            }
            else {
                double num2 = stk.top();
                stk.pop();

                double num1 = stk.top();
                stk.pop();

                double result = calculate(num1, num2, exp[i]);
                stk.push(result);
            }
        }

        double finalResult = stk.top();
        return finalResult;
    }
};

class PrefixEvaluation{
public:

    double calculate(double num1, double num2, char op) {
        switch (op) {
            case '+':
                return num1 + num2;
                break;
            case '-':
                return num1 - num2;
                break;
            case '*':
                return num1 * num2;
                break;
            case '/':
                if (num2 == 0)
                    return 0;
                else
                    return num1 / num2;
                break;
            case '^':
                return pow(num1, num2);
                break;
            default:
                return 0;
        }
    }

    double prefixEvaluate(string exp) {
        stack<double> stk;

        for (int i = exp.length() - 1; i >= 0; i--) {
            if (exp[i] == ' ') continue;

            if (isdigit(exp[i])) {
                string temp = "";
                while (exp.length() && isdigit(exp[i])) {
                    temp += exp[i];
                    i--;
                }
                stk.push(stod(temp));
                i++;
            }
            else {
                double num1 = stk.top();
                stk.pop();

                double num2 = stk.top();
                stk.pop();

                double result = calculate(num1, num2, exp[i]);
                stk.push(result);
            }
        }

        double finalResult = stk.top();
        return finalResult;
    }
};

#ifndef SERVER_BUILD
int main() {
    CheckParentheses check;

    cout << "\n";

    cout << "     PREFIX & POSTFIX  CALCULATOR  v1.0   \n";


    int choice;
    cout << "  Select mode:\n";
    cout << "    [1]  Prefix\n";
    cout << "    [2]  Postfix\n";
    cout << "\n  Your choice: ";
    cin >> choice;

    string expression;
    cout << "\n  Enter infix expression: ";
    cin >> expression;

    if (!check.balanced(expression)) {
        cout << "\n  ✗  Error: Unbalanced parentheses in expression.\n\n";
        return 1;
    }

    if (choice == 1) {
        InfixToPrefix prefixConverter;
        PrefixEvaluation prefixEvaluator;

        string prefixExp = prefixConverter.infToPre(expression);
        double result    = prefixEvaluator.prefixEvaluate(prefixExp);

        cout << "\n\n";
        cout << "  |  Mode       :  Prefix\n";
        cout << "  |  Infix      :  " << expression << "\n";
        cout << "  |  Prefix     :  " << prefixExp  << "\n";
        cout << "  |  Result     :  " << result     << "\n";
        cout << "  \n\n";

    } else if (choice == 2) {
        InfixToPostfix postfixConverter;
        PostfixEvaluation postfixEvaluator;

        string postfixExp = postfixConverter.infToPost(expression);
        double result     = postfixEvaluator.postfixEvaluate(postfixExp);

        cout << "\n  \n";
        cout << "  |  Mode       :  Postfix\n";
        cout << "  |  Infix      :  " << expression  << "\n";
        cout << "  |  Postfix    :  " << postfixExp  << "\n";
        cout << "  |  Result     :  " << result      << "\n";
        cout << "\n\n";

    } else {
        cout << "\n  ✗  Error: Invalid choice. Please enter 1 or 2.\n\n";
        return 1;
    }

    return 0;
}
#endif

