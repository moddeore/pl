#include <bits/stdc++.h>
#include<iostream>
using namespace std;


// Check if character is an operator
bool isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

// Check if character is an operand (letter or digit)
//bool isOperand(char c) {
//    return (isalnum(c)); // alphabets or numbers
//	
//}

bool isOperand(char c) {
    // Check if character is a digit (0-9) OR letter (A-Z or a-z)
    if ((c >= '0' && c <= '9') ||    // digit
        (c >= 'A' && c <= 'Z') ||    // uppercase letter
        (c >= 'a' && c <= 'z'))      // lowercase letter
        return true;
    return false;
}


// Return precedence of operators
int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

//Postfix -> Infix
string postfixToInfix(string postfix) {
    stack<string> st;
    for (size_t i = 0; i < postfix.size(); ++i) {
        char c = postfix[i];
        if (isOperand(c)) {
            st.push(string(1, c));
        }
        else if (isOperator(c)) {
            string op2 = st.top(); st.pop();
            string op1 = st.top(); st.pop();
            string expr = "(" + op1 + c + op2 + ")";
            st.push(expr);
        }
    }
    return st.top();
}

//Infix -> Postfix
string infixToPostfix(string infix) {
    stack<char> st;
    string postfix = "";
    for (size_t i = 0; i < infix.size(); ++i) {
        char c = infix[i];
        if (isOperand(c))
            postfix += c;
        else if (c == '(')
            st.push(c);
        else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                postfix += st.top();
                st.pop();
            }
            if (!st.empty()) st.pop();
        }
        else if (isOperator(c)) {
            while (!st.empty() && precedence(st.top()) >= precedence(c)) {
                if (c == '^' && st.top() == '^') break; // right-associative
                postfix += st.top();
                st.pop();
            }
            st.push(c);
        }
    }
    while (!st.empty()) {
        postfix += st.top();
        st.pop();
    }
    return postfix;
}

//Infix -> Prefix

string infixToPrefix(string infix) {
    reverse(infix.begin(), infix.end());
    for (size_t i = 0; i < infix.size(); ++i) {
        if (infix[i] == '(') infix[i] = ')';
        else if (infix[i] == ')') infix[i] = '(';
    }
    string postfix = infixToPostfix(infix);
    reverse(postfix.begin(), postfix.end());
    return postfix;
}


//Postfix -> Prefix

string postfixToPrefix(string postfix) {
    stack<string> st;
    for (size_t i = 0; i < postfix.size(); ++i) {
        char c = postfix[i];
        if (isOperand(c)) {
            st.push(string(1, c));
        }
        else if (isOperator(c)) {
            string op2 = st.top(); st.pop();
            string op1 = st.top(); st.pop();
            string expr = c + op1 + op2;
            st.push(expr);
        }
    }
    return st.top();
}


int main() {
    string infix = "(A-B/C)*(A/K-L)";
    string postfix = "ABC/-AK/L-*";

    cout << "Given Infix:   " << infix << endl;
    cout << "Given Postfix: " << postfix << endl << endl;

    cout << "1. Postfix to Infix  : " << postfixToInfix(postfix) << endl;
    cout << "2. Infix to Prefix   : " << infixToPrefix(infix) << endl;
    cout << "3. Postfix to Prefix : " << postfixToPrefix(postfix) << endl;
    cout << "4. Infix to Postfix  : " << infixToPostfix(infix) << endl;

    return 0;
}


