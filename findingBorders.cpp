#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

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


int main() {
	string s;
	cin >> s;
	int n = s.size();
	auto z = computeZArray(s);
	for (int i = z.size() - 1; i > 0; i--) {
		if (z[i] == n -i) {
			cout << z[i] << " ";
		}
	}
	cout << endl;

}