#include <iostream>
#include <vector>
using namespace std;

// Generate all permutations
void generatePermutations(vector<int>& a, int index) {
    if (index == a.size()) {
        for (int x : a)
            cout << x << " ";
        cout << endl;
        return;
    }

    for (int i = index; i < a.size(); i++) {
        swap(a[index], a[i]);

        generatePermutations(a, index + 1);

        // Backtracking
        swap(a[index], a[i]);
    }
}

// Generate combinations of size r
void generateCombinations(vector<int>& a,
                          vector<int>& current,
                          int start, int r) {
    if (current.size() == r) {
        for (int x : current)
            cout << x << " ";
        cout << endl;
        return;
    }

    for (int i = start; i < a.size(); i++) {
        current.push_back(a[i]);

        generateCombinations(a, current, i + 1, r);

        // Backtracking
        current.pop_back();
    }
}

// Generate all subsets
void generateSubsets(vector<int>& a,
                     vector<int>& current, int index) {
    if (index == a.size()) {
        cout << "{ ";
        for (int x : current)
            cout << x << " ";
        cout << "}" << endl;
        return;
    }

    // Include the current element
    current.push_back(a[index]);
    generateSubsets(a, current, index + 1);

    // Exclude the current element
    current.pop_back();
    generateSubsets(a, current, index + 1);
}

int main() {
    int n, r;

    cout << "Enter number of elements: ";
    cin >> n;

    if (n < 0) {
        cout << "Invalid number of elements.";
        return 0;
    }

    vector<int> a(n);

    cout << "Enter the elements: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    // Display permutations
    cout << "\nAll Permutations:\n";
    generatePermutations(a, 0);

    // Display combinations
    cout << "\nEnter combination size (r): ";
    cin >> r;

    if (r < 0 || r > n) {
        cout << "Invalid combination size.";
        return 0;
    }

    vector<int> current;

    cout << "\nAll Combinations:\n";
    generateCombinations(a, current, 0, r);

    // Display subsets
    cout << "\nAll Subsets:\n";
    generateSubsets(a, current, 0);

    return 0;
}

