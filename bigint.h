// bigint.h - big number calculator functions.
// Works on non-negative whole numbers of any size. Numbers are kept as strings,
// e.g. "12345", and every operation is done digit by digit, like on paper.
#ifndef BIGINT_H
#define BIGINT_H

#include <string>

using namespace std;

string clean(string a);                     // remove leading zeros
bool isSmaller(string a, string b);         // true if a < b
string add(string a, string b);        // a + b
string subtract(string a, string b);   // a - b (needs a >= b)
string multiply(string a, string b);  // school method, O(n^2)
string karatsuba(string a, string b);  // Karatsuba, O(n^1.585)
string divide(string a, string b, string& remainder);  // returns a / b, stores a % b
string power(string base, long long e);     // base ^ e (binary exponentiation)
string gcd(string a, string b);        // Euclidean algorithm

#endif
