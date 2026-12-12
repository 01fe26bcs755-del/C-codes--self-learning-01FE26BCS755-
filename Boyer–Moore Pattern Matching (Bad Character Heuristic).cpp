#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int NO_OF_CHARS = 256;

// Create the bad character table
void badCharHeuristic(const string& pattern,
                      int size, int badChar[]) {
    for (int i = 0; i < NO_OF_CHARS; i++)
        badChar[i] = -1;

    for (int i = 0; i < size; i++)
        badChar[(unsigned char)pattern[i]] = i;
}

// Boyer-Moore pattern searching
void boyerMooreSearch(const string& text,
                      const string& pattern) {
    int n = text.length();
    int m = pattern.length();

    if (m == 0) {
        cout << "Empty pattern is not allowed.\n";
        return;
    }

    if (m > n) {
        cout << "Pattern not found.\n";
        return;
    }

    int badChar[NO_OF_CHARS];

    badCharHeuristic(pattern, m, badChar);

    int shift = 0;
    bool found = false;

    while (shift <= n - m) {
        int j = m - 1;

        // Compare pattern from right to left
        while (j >= 0 &&
               pattern[j] == text[shift + j]) {
            j--;
        }

        if (j < 0) {
            cout << "Pattern found at index "
                 << shift << endl;

            found = true;

            if (shift + m < n) {
                shift += m - badChar[
                    (unsigned char)text[shift + m]];
            } else {
                shift += 1;
            }
        } else {
            int badCharShift = j - badChar[
                (unsigned char)text[shift + j]];

            shift += max(1, badCharShift);
        }
    }

    if (!found)
        cout << "Pattern not found.\n";
}

int main() {
    string text, pattern;

    cout << "Enter the text: ";
    getline(cin, text);

    cout << "Enter the pattern: ";
    getline(cin, pattern);

    boyerMooreSearch(text, pattern);

    return 0;
}
