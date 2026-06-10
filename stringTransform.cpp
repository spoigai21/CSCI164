#include <iostream>
#include <vector>
#include <map>
#include <string>

using namespace std;

int main()
{
    string s;
    cin >> s;
    int n = s.size();

    //bwt algo
    map<char, int> count;
    vector<int> occ(n);

    for (int i = 0; i < n; i++)
    {
        count[s[i]]++;
        occ[i] = count[s[i]];
    }


    map<char, int> rank;

    int pos = 0;

    for (auto [c, f] : count)
    {
        rank[c] = pos;
        pos += f;
    }

    vector<int> lastFirst(n);

    for (int i = 0; i < n; i++)
        lastFirst[i] = rank[s[i]] + occ[i] - 1;

    int row = -1;

    for (int i = 0; i < n; i++)
    {
        if (s[i] == '#')
        {
            row = i;
            break;
        }
    }

    string res(n-1,' ');

    for (int i = n - 2; i >= 0; i--)
    {
        row = lastFirst[row];
        res[i] = s[row];
    }

    cout << res << '\n';
}