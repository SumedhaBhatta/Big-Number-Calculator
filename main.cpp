// main.cpp - the calculator: reads "a op b" and prints the answer.
#include <iostream>
#include "bigint.h"
using namespace std;

int main() {
    cout << "Big Number Calculator\n";
    cout << "Type:  a + b   a - b   a * b   a / b   a % b   a ^ n   a gcd b\n";
    cout << "Type 'exit' to quit.\n\n";

    string a, op, b;
    while (cout << "> " && cin >> a) {
        if (a == "exit") break;
        cin >> op >> b;
        a = clean(a); b = clean(b);

        if (op == "+") cout << add(a, b) << "\n";
        else if (op == "-") {
            if (isSmaller(a, b)) cout << "-" << subtract(b, a) << "\n";
            else cout << subtract(a, b) << "\n";
        }
        else if (op == "*") cout << karatsuba(a, b) << "\n";
        else if (op == "/" || op == "%") {
            if (b == "0") { cout << "Cannot divide by zero\n"; continue; }
            string rem, q = divide(a, b, rem);
            cout << (op == "/" ? q : rem) << "\n";
        }
        else if (op == "^") cout << power(a, stoll(b)) << "\n";
        else if (op == "gcd") cout << gcd(a, b) << "\n";
        else cout << "Unknown operation\n";
    }
    return 0;
}
