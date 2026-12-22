#include <iostream>
#include <vector>
using namespace std;

int applyLine(int col, int x) {
    if (col == x) return x + 1;
    if (col == x + 1) return x;
    return col;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, p, q;

    while (cin >> n >> m >> p >> q) {
        if (n == 0 && m == 0 && p == 0 && q == 0) break;

        vector<int> lines(m);
        for (int i = 0; i < m; i++) cin >> lines[i];

        int cur = p;
        for (int i = 0; i < m; i++) {
            cur = applyLine(cur, lines[i]);
        }

        if (cur == q) {
            cout << "OK\n";
            continue;
        }

        // suffix[i][c] = نتیجه‌ی عبور از خطوط i تا m-1 اگر از ستون c شروع کنیم
        vector<vector<int>> suffix(m + 1, vector<int>(n + 1));

        for (int c = 1; c <= n; c++) {
            suffix[m][c] = c;
        }

        for (int i = m - 1; i >= 0; i--) {
            for (int c = 1; c <= n; c++) {
                int nxt = applyLine(c, lines[i]);
                suffix[i][c] = suffix[i + 1][nxt];
            }
        }

        bool found = false;
        cur = p;

        for (int y = 0; y <= m && !found; y++) {
            int A = cur;

            // خط جدید می‌تواند A را به A-1 یا A+1 ببرد
            if (A >= 2) {
                int x = A - 1;
                int newA = A - 1;
                if (suffix[y][newA] == q) {
                    cout << x << ' ' << y << '\n';
                    found = true;
                    break;
                }
            }

            if (A <= n - 1) {
                int x = A;
                int newA = A + 1;
                if (suffix[y][newA] == q) {
                    cout << x << ' ' << y << '\n';
                    found = true;
                    break;
                }
            }

            if (y < m) {
                cur = applyLine(cur, lines[y]);
            }
        }

        if (!found) {
            cout << "NG\n";
        }
    }

    return 0;
}