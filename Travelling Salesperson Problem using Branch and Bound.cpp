#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int n;
int cost[10][10];
bool visited[10];

int bestCost = INT_MAX;
vector<int> bestPath;

void tsp(int current, int count, int currentCost,
         vector<int>& path) {

    // All cities visited: return to starting city
    if (count == n) {
        if (cost[current][0] != 0) {
            int totalCost = currentCost + cost[current][0];

            if (totalCost < bestCost) {
                bestCost = totalCost;
                bestPath = path;
                bestPath.push_back(0);
            }
        }
        return;
    }

    // Calculate a lower bound for remaining travel
    int lowerBound = currentCost;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            int minEdge = INT_MAX;

            for (int j = 0; j < n; j++) {
                if (i != j && cost[i][j] > 0)
                    minEdge = min(minEdge, cost[i][j]);
            }

            if (minEdge != INT_MAX)
                lowerBound += minEdge;
        }
    }

    // Prune paths that cannot improve the best solution
    if (lowerBound >= bestCost)
        return;

    // Try visiting each unvisited city
    for (int i = 0; i < n; i++) {
        if (!visited[i] && cost[current][i] > 0) {
            visited[i] = true;
            path.push_back(i);

            tsp(i, count + 1,
                currentCost + cost[current][i], path);

            // Backtracking
            visited[i] = false;
            path.pop_back();
        }
    }
}

int main() {
    cout << "Enter number of cities (2 to 10): ";
    cin >> n;

    if (n < 2 || n > 10) {
        cout << "Invalid number of cities.\n";
        return 0;
    }

    cout << "Enter the cost matrix:\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> cost[i][j];

            if (cost[i][j] < 0) {
                cout << "Negative costs are not allowed.\n";
                return 0;
            }
        }
    }

    for (int i = 0; i < n; i++)
        visited[i] = false;

    vector<int> path;

    // Start from city 0
    visited[0] = true;
    path.push_back(0);

    tsp(0, 1, 0, path);

    if (bestCost == INT_MAX) {
        cout << "No valid tour exists.\n";
    } else {
        cout << "\nMinimum Tour: ";

        for (int city : bestPath)
            cout << city << " ";

        cout << "\nMinimum Tour Cost: " << bestCost << endl;
    }

    return 0;
}
