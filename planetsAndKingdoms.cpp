#include <cassert>
#include <iostream>
#include <set>
#include <unordered_map>
#include <queue>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;


template <class T>
struct edge
{
  T a, b;
  
  edge() {}
  
  edge(const T & a, const T & b): a(a), b(b)
  {}
};

template <class T,
          class VS = std::set<T>,
          class ES = std::set<edge<T>>>
class digraph
{

public:

  typedef T vertex;
  typedef VS vertexSet;
  typedef ES edgeSet;


  digraph()
  {

  }

  std::size_t n() const
  {
    return _t.size();  // number of vertices is size of _t
  }

  std::size_t m() const
  {
    std::size_t ans(0);

    for (auto p: _t)
      ans += p.second.size();

    return ans;
  }

  vertexSet V() const
  {
    vertexSet ans;

    for (auto p: _t)
      ans.insert(p.first);

    return ans;
  }

  edgeSet E() const
  {
    edgeSet ans;
    for (auto p: _t)
    {
      auto v = p.first;
      for (auto w: p.second)
        ans.insert(edge<T>(v, w));
    }
    return ans;
  }

  inline bool isVertex(const T & v) const
  {
    return (_t.count(v) != 0);
  }

  inline bool isEdge(const T & v, const T & w) const
  {
    return (isVertex(v) && isVertex(w) && _t.at(v).count(w) == 1);
  }

  inline vertexSet Adj(const T & v) const
  {
    assert(isVertex(v));
    return _t.at(v);
  }

  inline std::size_t outdeg(const T & v) const
  {
    assert(isVertex(v));
    return _t.at(v).size();
  }

  std::size_t indeg(const T & v) const
  {
    assert(isVertex(v));
    std::size_t ans(0);
    for (auto & s: V())
      ans += Adj(s).count(v);
    return ans;
  }
    

  inline void addVertex(const T & v)
  {
    if (isVertex(v))
      return;

    _t[v] = vertexSet();

  }

  inline void addEdge(const T & v, const T & w)
  {
     assert(isVertex(v) && isVertex(w));
    _t[v].insert(w);
  }

  inline void removeEdge(const T & v, const T & w)
  {
    if (!isEdge(v, w))
      return;

    _t.at(v).erase(w);
  }

  digraph reverse() const
  {
     digraph ans;
     vertexSet vs = V();
 
     for (auto &v: vs)
       ans.addVertex(v);

     for (auto &v: vs)
       for (auto &w: Adj(v))
         ans.addEdge(w, v);

     return ans;
   }

protected:

  std::unordered_map<vertex, vertexSet> _t;

};

void dfsFirstPass(const digraph<int>& g, vector<bool>& visited, stack<int>& s, int curr) {
  visited[curr] = true;
  for(const auto& neighbor : g.Adj(curr)) {
    if(!visited[neighbor]) dfsFirstPass(g, visited, s, neighbor);
  }

  s.push(curr);

}

void dfsSecondPass(const digraph<int>& g, vector<bool>& visited, int curr, vector<int>& res, const int& componentCount) {
  visited[curr] = true;
  res[curr] = componentCount;
  for(const auto& neighbor : g.Adj(curr)) {
    if(!visited[neighbor]) dfsSecondPass(g, visited, neighbor, res, componentCount);
  }
}



vector<int> kosarajuAlgo(const digraph<int>& g, stack<int>& s, const int& n) {
  vector<bool> visited(n+1, false);
  digraph<int> gR = g.reverse();
  vector<int> res(n+1);
  int componentCount = 0;

  while(!s.empty()) {
    int t = s.top();
    s.pop();
    if(!visited[t]) {
      //call 2nd dfs
      componentCount += 1;
      dfsSecondPass(gR, visited, t, res, componentCount);

    }
    res[0] = componentCount;
  }
  return res;

}



int main() {
  int n, m;

  cin >> n >> m;
  digraph<int> G;

  for(int i = 1; i <= n; i++) G.addVertex(i);

  int a, b;

  for(int i = 0; i < m; i++) {
    cin >> a >> b;
    G.addEdge(a, b);
  }

  vector<bool> visited(n+1, false);
  stack<int> s;
  for(int i = 1; i <= n; i++) if(!visited[i]) dfsFirstPass(G, visited, s, i);
  vector<int> res = kosarajuAlgo(G, s, n);
  cout << res[0] << "\n";  
  for (int i = 1; i <= n; i++) cout << res[i] << " ";
  cout << "\n";
  return 0;


}
