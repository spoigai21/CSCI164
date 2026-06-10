#include <iostream>
#include <vector>

using namespace std;


vector<vector<int>> get_sets(int n) {
	int left;
	int right;
	vector<int> setOne;
	vector<int> setTwo;
	if (n % 4 == 0) {
		left = 1, right = n;
		while(left < right) {
			setOne.push_back(left);
			setOne.push_back(right);
			left += 1;
			right -= 1;
		
			setTwo.push_back(left);
			setTwo.push_back(right);
			left += 1;
			right -= 1;
		}

	} else if (n % 4 == 3) {
		setOne.push_back(3);
		setTwo.push_back(1);
		setTwo.push_back(2);

		left = 4, right = n;
		while(left < right) {
			setOne.push_back(left);
			setOne.push_back(right);
			left += 1;
			right -= 1;
		
			setTwo.push_back(left);
			setTwo.push_back(right);
			left += 1;
			right -= 1;
		}
	}

	return {setOne, setTwo};


}

void print(vector<int> a) {
	cout << a.size() << endl;
	for (auto i : a) cout << i << " ";
		cout << "\n";
}


int main() {
	int n;
	cin >> n;
	if (n % 4 != 0 && n % 4 != 3) {
		cout << "NO\n";
	} else {
		cout << "YES\n";
		vector<vector<int>> res = get_sets(n);
		print(res[0]);
		print(res[1]);
	}

	return 0;
}
