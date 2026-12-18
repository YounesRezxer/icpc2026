#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;

    int packages = 0;
    int answer = 0;

    for (int i = 0; i < n; i++) {
        if (s[i] == '1') {
            answer++;
            packages = 2;
        } else {
            if (packages > 0) {
                answer++;
                packages--;
            }
        }
    }

    cout << answer << '\n';
    return 0;
}