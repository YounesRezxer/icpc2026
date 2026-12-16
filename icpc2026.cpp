#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <array>
#include <numeric>
#include <climits>
#include <tuple>
#include <stack>
#include <queue>
#include <cmath>
#include <map>
#include <set>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long l, y, x, r;
    cin >> l >> y >> x >> r;

    long long L = max(l, x);
    long long R = min(r, y);

    cout << max(0LL, R - L + 1) << '\n';
    return 0;
}