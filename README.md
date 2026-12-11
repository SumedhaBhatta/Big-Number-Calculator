# Big Number Calculator (C++)

A calculator for whole numbers of any size. C++ `long long` can only hold about
19 digits, so this program stores numbers as strings and does every operation
digit by digit, the same way it is done on paper.

## Features

- Addition, subtraction, multiplication, division and remainder
- Power (a ^ n) using binary exponentiation
- GCD using the Euclidean algorithm
- Works with numbers that have thousands of digits

## Algorithms Used

| Operation | Method | Time Complexity |
|---|---|---|
| Addition / Subtraction | Digit by digit with carry / borrow | O(n) |
| Multiplication | Karatsuba algorithm (normal method for small numbers) | O(n^1.585) |
| Division / Remainder | Long division | O(n × m) |
| Power | Binary exponentiation | O(log n) multiplications |
| GCD | Euclidean algorithm | O(log n) divisions |

### Karatsuba Multiplication

Normal multiplication multiplies every digit by every digit, which takes O(n²)
time. Karatsuba splits each number into two halves and needs only 3 smaller
multiplications instead of 4:

    a = aHigh × 10^h + aLow
    b = bHigh × 10^h + bLow

    z2 = aHigh × bHigh
    z0 = aLow × bLow
    z1 = (aHigh + aLow) × (bHigh + bLow) − z2 − z0

    a × b = z2 × 10^(2h) + z1 × 10^h + z0

Doing this recursively reduces the time to O(n^1.585). For small numbers
(32 digits or fewer) the normal method is used, since it is faster at that size.

### Binary Exponentiation

Instead of multiplying the base n times, the base is squared at each step and
the exponent is halved. Computing 3^1000000 needs about 40 multiplications
instead of a million.

### Euclidean GCD

Uses the rule gcd(a, b) = gcd(b, a mod b) and repeats until b becomes 0.

## How to Run

    g++ -std=c++17 -O2 bigint_simplest.cpp -o calc
    ./calc

## Example

    > 123456789012345678901234567890 * 987654321098765432109876543210
    121932631137021795226185032733622923332237463801111263526900
    > 2 ^ 100
    1267650600228229401496703205376
    > 1234 / 5
    246
    > 1234 % 5
    4
    > 48 gcd 18
    6
    > 5 - 8
    -3
    > exit

## Limitations

- Inputs must be non-negative whole numbers (subtraction can still give a
  negative answer)
- No decimal numbers

## Future Improvements

- Support for negative numbers in all operations
- Store 9 digits per integer instead of 1 digit per character for better speed
- Faster division algorithm
