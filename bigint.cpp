
#include "bigint.h"
#include <algorithm>
using namespace std;

// Remove leading zeros: "000123" -> "123", "000" -> "0"
string clean(string a) {
    int i = 0;
    while (i < (int)a.size() - 1 && a[i] == '0') i++;
    return a.substr(i);
}

// Returns true if a < b
bool isSmaller(string a, string b) {
    a = clean(a); b = clean(b);
    if (a.size() != b.size()) return a.size() < b.size();
    return a < b;  // same length: normal string comparison works
}

// Addition: go from the last digit to the first, carrying over.
string add(string a, string b) {
    string result = "";
    int i = a.size() - 1, j = b.size() - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        result += char('0' + sum % 10);
        carry = sum / 10;
    }
    reverse(result.begin(), result.end());
    return clean(result);
}

// Subtraction a - b (a must be >= b): borrow when a digit goes below 0.
string subtract(string a, string b) {
    string result = "";
    int i = a.size() - 1, j = b.size() - 1, borrow = 0;
    while (i >= 0) {
        int diff = (a[i--] - '0') - borrow;
        if (j >= 0) diff -= b[j--] - '0';
        borrow = diff < 0;
        if (diff < 0) diff += 10;
        result += char('0' + diff);
    }
    reverse(result.begin(), result.end());
    return clean(result);
}

// Normal multiplication: every digit times every digit. O(n^2).
string multiply(string a, string b) {
    int n = a.size(), m = b.size();
    string result(n + m, '0');
    for (int i = n - 1; i >= 0; i--) {
        int carry = 0;
        for (int j = m - 1; j >= 0; j--) {
            int cur = (result[i + j + 1] - '0') + (a[i] - '0') * (b[j] - '0') + carry;
            result[i + j + 1] = char('0' + cur % 10);
            carry = cur / 10;
        }
        result[i] = char(result[i] + carry);
    }
    return clean(result);
}

// Karatsuba multiplication. Split each number into a high half and a low half:
//   a = aHigh * 10^h + aLow,   b = bHigh * 10^h + bLow
// Then only 3 multiplications are needed instead of 4:
//   z2 = aHigh * bHigh
//   z0 = aLow * bLow
//   z1 = (aHigh + aLow) * (bHigh + bLow) - z2 - z0
//   a * b = z2 * 10^(2h) + z1 * 10^h + z0
string karatsuba(string a, string b) {
    int n = max(a.size(), b.size());
    if (n <= 32) return multiply(a, b);  // small numbers: normal way is faster

    // Make both numbers the same length by adding zeros in front.
    a = string(n - a.size(), '0') + a;
    b = string(n - b.size(), '0') + b;
    int h = n / 2;  // number of digits in the low half

    string aHigh = a.substr(0, n - h), aLow = a.substr(n - h);
    string bHigh = b.substr(0, n - h), bLow = b.substr(n - h);

    string z2 = karatsuba(aHigh, bHigh);
    string z0 = karatsuba(aLow, bLow);
    string z1 = karatsuba(add(aHigh, aLow), add(bHigh, bLow));
    z1 = subtract(subtract(z1, z2), z0);

    // Multiplying by 10^k is just adding k zeros at the end.
    return add(add(z2 + string(2 * h, '0'), z1 + string(h, '0')), z0);
}

// Long division: bring down one digit at a time and count how many times
// b fits into the current part (at most 9 times).
// Returns the quotient, and stores the remainder in 'remainder'.
string divide(string a, string b, string& remainder) {
    string quotient = "", current = "0";
    for (char digit : a) {
        current = clean(current + digit);
        int count = 0;
        while (!isSmaller(current, b)) {
            current = subtract(current, b);
            count++;
        }
        quotient += char('0' + count);
    }
    remainder = current;
    return clean(quotient);
}

// Binary exponentiation: a^e using about log2(e) multiplications.
// If e is odd, multiply the answer by the base. Then square the base, halve e.
string power(string base, long long e) {
    string result = "1";
    while (e > 0) {
        if (e % 2 == 1) result = karatsuba(result, base);
        base = karatsuba(base, base);
        e /= 2;
    }
    return result;
}

// Euclidean GCD: gcd(a, b) = gcd(b, a % b), stop when b becomes 0.
string gcd(string a, string b) {
    while (b != "0") {
        string r;
        divide(a, b, r);
        a = b;
        b = r;
    }
    return a;
}
