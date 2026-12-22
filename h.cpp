#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

pair<vector<int>, int> bfs(int start, const vector<vector<int>>& g) {
    int n = (int)g.size() - 1;
    vector<int> dist(n + 1, -1);
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    int farthest = start;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (dist[u] > dist[farthest]) {
            farthest = u;
        }

        for (int v : g[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    return { dist, farthest };
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> g(n + 1);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }


    auto first = bfs(1, g);
    int s = first.second;


    auto fromS = bfs(s, g);
    vector<int> distS = fromS.first;
    int t = fromS.second;

    auto fromT = bfs(t, g);
    vector<int> distT = fromT.first;

    int diameter = distS[t];

    vector<int> freq(n + 1, 0);

    for (int v = 1; v <= n; v++) {
        int ecc = max(distS[v], distT[v]);
        freq[ecc]++;
    }

    long long less = 0; 

    for (int k = 1; k <= n; k++) {
        less += freq[k - 1];

        long long answer;

        if (k > diameter) {
            answer = n;
        }
        else {
            answer = 1 + less;
        }

        cout << answer << (k == n ? '\n' : ' ');
    }

    return 0;
}