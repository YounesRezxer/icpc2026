#include <iostream>
#include <vector>
#include <set>
using namespace std;

static const long long MOD = 998244353;
static const int MAXN = 10000;

long long modPow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<long long> fact(MAXN + 1), invFact(MAXN + 1);
    fact[0] = 1;
    for (int i = 1; i <= MAXN; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    invFact[MAXN] = modPow(fact[MAXN], MOD - 2);
    for (int i = MAXN; i >= 1; i--) {
        invFact[i - 1] = invFact[i] * i % MOD;
    }

    auto C = [&](int n, int r) -> long long {
        if (r < 0 || r > n) return 0;
        return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
    };

    while (true) {
        int n, k;
        cin >> n >> k;

        if (n == 0 && k == 0) break;

        vector<int> s(n + 1), t(n + 1);
        for (int i = 1; i <= n; i++) cin >> s[i];
        for (int i = 1; i <= n; i++) cin >> t[i];

        vector<int> posS(n + 1), rankT(n + 1);

        for (int i = 1; i <= n; i++) {
            posS[s[i]] = i;
            rankT[t[i]] = i;
        }

        vector<int> r(n + 1);
        for (int i = 1; i <= n; i++) {
            r[i] = rankT[s[i]];
        }

        vector<char> mandatory(n + 1, false);
        vector<char> forbidden(n + 1, false);

        int mandatoryCount = 0;

        for (int i = 1; i < n; i++) {
            if (r[i] > r[i + 1]) {
                mandatory[i + 1] = true;
                mandatoryCount++;
            }
        }

        // M[u] = max rank of v > u that appears before u in t
        vector<int> M(n + 1, 0);
        set<int> ranks;

        for (int u = n; u >= 1; u--) {
            int ru = rankT[u];

            auto it = ranks.lower_bound(ru);
            if (it != ranks.begin()) {
                --it;
                M[u] = *it;
            }

            ranks.insert(ru);
        }

        bool possible = true;

        for (int u = 1; u <= n; u++) {
            if (M[u] == 0) continue;

            int pos = posS[u];

            if (pos == 1) {
                possible = false;
                break;
            }

            int rp = r[pos - 1];
            int ru = rankT[u];

            if (!(rp >= M[u] && rp < ru)) {
                possible = false;
                break;
            }

            forbidden[pos] = true;
        }

        if (!possible) {
            cout << 0 << '\n';
            continue;
        }

        int forbiddenCount = 0;

        for (int q = 2; q <= n; q++) {
            if (forbidden[q] && !mandatory[q]) {
                forbiddenCount++;
            }
        }

        int freeCuts = (n - 1) - mandatoryCount - forbiddenCount;
        int baseBlocks = mandatoryCount + 1;

        if (baseBlocks > k) {
            cout << 0 << '\n';
            continue;
        }

        int limit = k - baseBlocks;
        if (limit > freeCuts) limit = freeCuts;

        long long answer = 0;

        for (int j = 0; j <= limit; j++) {
            answer += C(freeCuts, j);
            if (answer >= MOD) answer -= MOD;
        }

        cout << answer % MOD << '\n';
    }

    return 0;
}