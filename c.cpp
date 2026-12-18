#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<string> grid(n);
    for (int i = 0; i < n; i++) cin >> grid[i];

    vector<string> out = grid;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '#') {
                out[i][j] = '#';
                out[i][j + 1] = '#';
                out[i + 1][j] = '#';
                out[i + 1][j + 1] = '#';
            }
        }
    }

    for (int i = 0; i < n; i++) {
        cout << out[i] << '\n';
    }

    return 0;
}