#include <bits/stdc++.h>
using namespace std;

// Function for Extended Euclidean Algorithm
// It returns gcd(a, b) and updates x, y such that: a*x + b*y = gcd(a, b)
long long extended_gcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) {
        x = (a >= 0 ? 1 : -1);  // Handle sign when a < 0
        y = 0;
        return llabs(a);
    }
    long long x1, y1;
    long long g = extended_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b, c;
    cout << "Enter values for a, b, c (in equation a*x + b*y = c): ";
    cin >> a >> b >> c;

    // Special case: both a and b are zero
    if (a == 0 && b == 0) {
        if (c == 0)
            cout << "Infinite solutions (0 = 0)\n";
        else
            cout << "No solution exists.\n";
        return 0;
    }

    // Handle case where a = 0
    if (a == 0) {
        if (c % b == 0)
            cout << "Solution: x can be any integer, y = " << (c / b) << "\n";
        else
            cout << "No integer solution.\n";
        return 0;
    }

    // Handle case where b = 0
    if (b == 0) {
        if (c % a == 0)
            cout << "Solution: x = " << (c / a) << ", y can be any integer\n";
        else
            cout << "No integer solution.\n";
        return 0;
    }

    long long x0, y0;
    long long g = extended_gcd(llabs(a), llabs(b), x0, y0);

    // Adjust sign based on a and b
    if (a < 0) x0 = -x0;
    if (b < 0) y0 = -y0;

    // Check if gcd divides c
    if (c % g != 0) {
        cout << "No integer solutions since gcd(" << a << ", " << b << ") = " << g
             << " does not divide " << c << ".\n";
        return 0;
    }

    // Scale the solution for equation a*x + b*y = c
    long long scale = c / g;
    x0 *= scale;
    y0 *= scale;

    cout << "\nParticular solution:\n";
    cout << "x0 = " << x0 << ", y0 = " << y0 << "\n";

    cout << "\nGeneral solution (t is any integer):\n";
    cout << "x = " << x0 << " + (" << b / g << ")*t\n";
    cout << "y = " << y0 << " - (" << a / g << ")*t\n";

    return 0;
}
