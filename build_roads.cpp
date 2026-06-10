#include <iostream>
#include <vector>
#include "graph.h"

using namespace std;


void dfs(graph<int>& G, vector<bool>& visited, int current) {
	if (!visited[current]) {
		visited[current] = true;
		for(auto neighbor : G.Adj(current)) {
			dfs(G, visited, neighbor);
		}
	}
}



vector<int> disconnectedGraphVertices(graph<int>& G) {
	// store a vertex from every disconnected graph
	//store vertices from each one and return all of them
	//if no disconnected graph then there wil only be one vertex
	int n = G.n();
	vector<bool> visited(n, false);
	vector<int> res;
	

	for(int i = 1; i <= n; i++) {
		if (!visited[i]) {
			res.push_back(i);
			dfs(G, visited, i);
		}
	}

	return res;

}




int main() {
	int n, m;
	cin >> n >> m;
	graph<int> G;

	for (int i = 1; i <= n; i++) { G.addVertex(i); }

	int num1, num2;

	for (int j = 1; j <= m; j++) {
		cin >> num1 >> num2;
		G.addEdge(num1, num2);
	}

	vector<int> disconnections = disconnectedGraphVertices(G);

	int numRoadsToAdd = disconnections.size()-1;

	cout << numRoadsToAdd << endl;
	for (int k = 0; k < numRoadsToAdd; k++) {
		cout << disconnections[k] << " " << disconnections[k + 1] << endl;
	}




	return 0;
}