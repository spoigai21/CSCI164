#include <iostream>
#include <vector>
#include <string>

using namespace std;

int booth(string s) {
	int n = s.size();
	s += s;
	vector<int> f(2*n, -1);
	int k = 0;
	for (int j = 1; j < 2*n; j++) {
		char sj = s[j];
		int i = f[j - k - 1];
		while(i!=-1 && sj != s[k+i+1]) {
			if (sj < s[k+i+1]) { k = j-i-1; }
			i = f[i];
		}

		if(sj != s[k+i+1]) {
			if(sj < s[k]) { k = j; }
			f[j-k] = -1;
		} else {
			f[j-k] = i+1;
		}
	}
	return k;
}

int main() {
	string s;
	cin >> s;
	int index = booth(s);
	int n = s.size();

	string res = s.substr(index, n-index);
	res += s.substr(0, index);
	cout << res << endl;

}