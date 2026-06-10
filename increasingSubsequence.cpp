#include <iostream>
#include <vector>
#include <climits>

using namespace std;



int main() {
	int n;
	cin >> n;
	vector<int> arr;

    for (int i = 0; i < n; ++i)
    {
        int x;
        cin >> x;

        int l = 0;
        int r = arr.size();

        while (l < r)
        {
            int mid = (l + r) / 2;

            if (arr[mid] < x)
                l = mid + 1;
            else
                r = mid;
        }

        if (l == arr.size())
            arr.push_back(x);
        else
            arr[l] = x;
    }

    cout << arr.size() << endl;


}