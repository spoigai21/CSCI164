#include <cassert>
#include <iostream>
#include <set>
#include <map>
#include <algorithm>
#include <unordered_map>
#include <vector>

using namespace std;

template <class T>
struct edge
{
    T a, b;
    edge() {}
    edge(const T & a, const T & b): a(a), b(b) {}
};

template <class T>
bool operator <(const edge<T> &e1, const edge<T> &e2)
{
    return ((e1.a < e2.a) || ((e1.a == e2.a) && (e1.b < e2.b)));
}

template <class T>
ostream & operator << (ostream & os, const edge<T> & e)
{
    os << "{" << e.a << ", " << e.b << "}";
    return os;
}

template <class T,
          class VS = std::set<T>,
          class ES = std::set<edge<T>>>
class graph
{
public:
    typedef T vertex;
    typedef VS vertexSet;
    typedef ES edgeSet;

    graph() {}

    size_t n() const { return _t.size(); }

    size_t m() const
    {
        size_t ans = 0;
        for (auto p : _t) ans += p.second.size();
        return ans / 2;
    }

    vertexSet V() const
    {
        vertexSet ans;
        for (auto p : _t) ans.insert(p.first);
        return ans;
    }

    const vertexSet & Adj(const T & v) const
    {
        assert(isVertex(v));
        return _t.at(v);
    }

    bool isVertex(const T & v) const
    {
        return (_t.count(v) != 0);
    }

    void addVertex(const T & v)
    {
        if (!isVertex(v))
            _t[v] = vertexSet();
    }

    void addEdge(const T & v, const T & w)
    {
        _t[v].insert(w);
        _t[w].insert(v);
    }


private:
    map<vertex, vertexSet> _t;
};

  struct info {
    std::size_t pre, low;
    std::size_t parent;

    info(std::size_t a = 0, std::size_t b = 0, std::size_t p = 0): pre(a), low(b), parent(p) {}
  };

void findCutVertices(const graph<int>& g, int current, int parent, unordered_map<int, info>& c, size_t &t, set<int>& res) {
        
    size_t nc = 0;
    c[current] = info(++t, 0, parent);
    c[current].low = c[current].pre;

    bool nonroot = (current!=parent);

    for (auto& neighbor : g.Adj(current)) {
        if(c.count(neighbor) == 0) {
            nc++;
            findCutVertices(g, neighbor, current, c, t, res);
            c[current].low = min(c[current].low, c[neighbor].low);

            if(nonroot && c[neighbor].low >= c[current].pre) {
                res.insert(current);
            }

        } else if (neighbor!=parent) {
            //back edge
            c[current].low = min(c[current].low, c[neighbor].pre);
        }
    }
    if(!nonroot && nc > 1) {
        //root
        res.insert(current);
    }
}

int main() {
    int n, m;
    cin >> n >> m;

    graph<int> G;

    for(int i = 1; i <= n; i++) {
        G.addVertex(i);
    }

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        G.addEdge(a, b);
    }

    
    unordered_map<int, info> c;
    set<int> res;
    size_t time = 0;
    
    for (const int& vertex : G.V()) {
        if(c.count(vertex) == 0) {
            findCutVertices(G, vertex, vertex, c, time, res);
        }
    }

    cout << res.size() << endl;

    for(int i : res) {
        cout << i << " ";
    }
    cout << "\n";

}

