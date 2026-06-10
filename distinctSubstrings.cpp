#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

string s;
int n;

vector<int> SA;
vector<int> pos;
vector<int> temp;
vector<int> LCP;
int gap;

bool comp(int x, int y)
{
    if (pos[x] != pos[y])
        return pos[x] < pos[y];
    x += gap;
    y += gap;

    if (x < n && y < n)
        return pos[x] < pos[y];

    return x > y;
}

vector<int> compute_SA(string s)
{
    int n = s.size();

    SA.resize(n);
    pos.resize(n);
    temp.resize(n);

    for (int i = 0; i < n; ++i)
    {
        SA[i] = i;
        pos[i] = s[i];
    }

    for (gap = 1;; gap *= 2)
    {
        sort(SA.begin(), SA.end(), comp);

        for (int i = 0; i < n - 1; ++i)
            temp[i + 1] = temp[i] + comp(SA[i], SA[i + 1]);

        for (int i = 0; i < n; ++i)
            pos[SA[i]] = temp[i];

        if (temp[n - 1] == n - 1)
            break;
    }

    return SA;
}

vector<int> compute_AS(vector<int> SA)
{
    int n = SA.size();

    vector<int> AS(n);

    for (int i = 0; i < n; ++i)
        AS[SA[i]] = i;

    return AS;
}

vector<int> compute_LCP(string s, vector<int> SA)
{
    int n = s.size();

    vector<int> AS = compute_AS(SA);

    vector<int> LCP(n, 0);

    int l = 0;

    for (int i = 0; i < n; ++i)
    {
        if (AS[i] == n - 1)
            continue;

        int j = SA[AS[i] + 1];

        while (i + l < n && j + l < n && s[i + l] == s[j + l])
            ++l;

        LCP[AS[i]] = l;

        if (l)
            --l;
    }

    return LCP;
}

int main()
{
    cin >> s;

    n = s.size();

    vector<int> SA = compute_SA(s);
    vector<int> LCP = compute_LCP(s, SA);

    long long ans = 0;

    for (int i = 0; i < n; ++i)
    {
        int suffixLength = n - SA[i];

        ans += suffixLength - LCP[i];
    }

    cout << ans << endl;
}