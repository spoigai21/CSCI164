#include <iostream>
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

vector<int> computeZArray(string s) {
int l(0), r(1), n(s.size());

  vector<int> z(n, 0);   // holds z-values, initialized to 0

  for (int i = 1; i < n; ++i)
    {
      int x;

      if (r <= i)   // case a, brute force
	{
	  for (x = 0; x + i < n && s[x] == s[x+i]; ++x)
	    ;
	  z[i] = x;
	  l = i;
	  r = i + z[i];
	}

      else if (i + z[i-l] < r)   // case b
	z[i] = z[i-l];

      else
	{
	  for (x = r-i; x+i < n && s[x] == s[x+i]; ++x)
	    ;
	  z[i] = x;
	  l = i;
	  r = i + z[i];
	}
    }
  return z;
}

vector<int> compute_Kp(string s, vector<int> z) {
	int n = s.size();
	vector<int> ans(n, 0);

	for (int i = n-1; i > 0; --i)
		ans[i + z[i] -1] = z[i];

 	return ans;
}

vector<int> compute_K(string s, vector<int> Kp) {
	int n = s.size();
	vector<int> ans(n, 0);

	ans[n-1] = Kp[n-1];
	for (int j = n-2; j > 0; --j)
		ans[j] = max(Kp[j], ans[j+1]-1);
	return ans;
}



int main() {
	string s;
	cin >> s;
	auto zscore = computeZArray(s);
	auto kmp = compute_Kp(s, zscore);
	kmp = compute_K(s, kmp);
	for (auto i : zscore) cout << i << " ";
	cout << endl;
	for (auto i : kmp) cout << i << " ";
	cout << endl;
}