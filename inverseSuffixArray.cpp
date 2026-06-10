#include <iostream>
#include <algorithm>
#include <string>
#include <vector>

using namespace std;



int main() {
	int n; int x;
	cin >> n;
	vector<int> suffix(n, 0);
	for (int i = 0; i<n; i++) {
		cin >> x;
		suffix[i] = x - 1;
	}

	vector<int> rank(n+1, 0);
	for (int i = 0; i < n; i++) 
		rank[suffix[i]] = i;
	vector<char> res(n);
	res[suffix[0]] = 'a';

	for(int k = 1; k < n; k++) {
		int i = suffix[k-1];
		int j = suffix[k];

		if(rank[i+1] < rank[j+1]) {
			res[j] = res[i];
		} else {
			res[j] = res[i] + 1;
			
			if(res[j] > 'z') {
				cout << "-1" << endl;
				return 0;
			}

		}
	}

	for (char s : res) {
		cout << s;
	}
	cout << "\n";


	return 0;
}