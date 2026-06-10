#include <cassert>
#include <iostream>
#include <unordered_set>
#include <set>
#include <map>
#include <vector>
#include <stack>

using namespace std;


class graph
{
public:
    graph()
    {
    }
    vector<int> visited;
    int n;

    graph(int n_)
    {
        n = n_;
        t.resize(n + 1);
        visited.resize(n + 1, false);
    }

    int deg(int node)
    {
        return t[node].size();
    }

    void add_edge(int a, int b)
    {
        t[a].insert(b);
        t[b].insert(a);
    }

    vector<set<int>> adj_list()
    {
        return t;
    }
    void DFS(int node)
    {
        // mark the node as visited
        visited[node] = true;
        // then we want to grab the int valud e form the set form the ajacency list
        for (auto child : t[node])
        {
            if (visited[child] == false)
            {
                DFS(child);
            }
        }
      }
private:
	vector<set<int>> t;
    };


bool isConnected(graph& g) {
    g.DFS(1);
    for (int i = 1; i <= g.n; i++) {
        if (g.deg(i) > 0 && !g.visited[i]) {
            return false;
        }
    }
    return true;
}

bool checkValid(graph& g) {
    for (int i = 1; i <= g.n; i++) {
        if (g.deg(i) % 2 != 0) {
            return false;
        }
    }
    if (!isConnected(g)) return false;
    return true;
}

void findEulerianCycle(graph& g, int v, vector<int>& path) {
    vector<set<int>> copy = g.adj_list();
    stack<int> st;
    st.push(v);
    while (!st.empty()) {
        int curr = st.top();
        if (!copy[curr].empty()) {
            int neighbor = *copy[curr].begin();
            copy[curr].erase(neighbor);
            copy[neighbor].erase(curr);
            st.push(neighbor);
        } else {
            st.pop();
            path.push_back(curr);
        }
    }
}


int main() {

	int n, m;
	cin >> n >> m;

    graph G(n);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        G.add_edge(a, b);
    }

	if(!checkValid(G)) {
		cout << "IMPOSSIBLE" << endl;
	} else {
		vector<int> res;

		findEulerianCycle(G, 1, res);
		for(auto i : res) {
			cout << i << " ";
		}
		cout << "\n";

	}



	return 0;
}