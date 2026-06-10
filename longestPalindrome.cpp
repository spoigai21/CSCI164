#include <iostream>
#include <vector>
#include <string>
using namespace std;

string manacher(const string& s) {
    string t = "^";
    for (char c : s) {
        t += "#";
        t += c;
    }
    t += "#$";

    int n = t.size();

    vector<int> P(n, 0);

    int center = 0;
    int right = 0;

    for (int i = 1; i < n - 1; i++) {

        int mirror = 2 * center - i;

        if (i < right) {
            P[i] = min(right - i, P[mirror]);
        }

        while (t[i + 1 + P[i]] == t[i - 1 - P[i]]) {
            P[i]++;
        }

        if (i + P[i] > right) {
            center = i;
            right = i + P[i];
        }
    }

    int maxLen = 0;
    int centerIndex = 0;

    for (int i = 1; i < n - 1; i++) {
        if (P[i] > maxLen) {
            maxLen = P[i];
            centerIndex = i;
        }
    }

    int start = (centerIndex - maxLen) / 2;

    return s.substr(start, maxLen);
}

int main() {

    string s;
    cin >> s;
    cout << manacher(s) << endl;
    return 0;
}