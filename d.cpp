#include <iostream>
#include <string>
using namespace std;

bool isNeneServer(int totalPoints) {
    if (totalPoints == 0) return true;

    int group = (totalPoints - 1) / 2;
    return group % 2 == 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int prevN = 0, prevS = 0;

    for (int idx = 1; idx <= n; idx++) {
        string rec;
        cin >> rec;

        int pos = (int)rec.find('-');
        int X = stoi(rec.substr(0, pos));
        int Y = stoi(rec.substr(pos + 1));

        int total = X + Y;

        int curN, curS;
        if (isNeneServer(total)) {
            curN = X;
            curS = Y;
        }
        else {
            curN = Y;
            curS = X;
        }

        bool ok = true;

        if (curN > 11 || curS > 11) ok = false;
        if (curN < prevN || curS < prevS) ok = false;
        if (curN == 11 && curS == 11) ok = false;

        if (prevN == 11 || prevS == 11) {
            if (curN != prevN || curS != prevS) {
                ok = false;
            }
        }

        if (!ok) {
            cout << "error " << idx << '\n';
            return 0;
        }

        prevN = curN;
        prevS = curS;
    }

    cout << "ok\n";
    return 0;
}