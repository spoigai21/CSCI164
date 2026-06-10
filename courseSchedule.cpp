#include <cassert>
#include <iostream>
#include <set>
#include <unordered_map>
#include <queue>
#include <vector>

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

vector<int> kahnAlgorithm(digraph<int> g, size_t n) {
  queue<int> next;
  vector<int> res;
  vector<int> indegrees(n+1, 0);

  for(int i = 1; i <= n; i++) {
    for(int neighbor : g.Adj(i)) {
      indegrees[neighbor] += 1;
    }
  }

  for(int i = 1; i <= n; i++)
    if(indegrees[i] == 0)
      next.push(i); 

  while(!next.empty()) {
    int curr = next.front(); next.pop();
    res.push_back(curr);

    for(int neighbor : g.Adj(curr)) {
      indegrees[neighbor] -= 1;
      if(indegrees[neighbor] == 0) {
        next.push(neighbor);
      }
    }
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

  vector<int> res = kahnAlgorithm(G, n);
  if (res.size() == n) {
    for (const int& i : res) cout << i << " ";
    cout << "\n";

  } else {
    cout << "IMPOSSIBLE" << endl;
  }

}
