#include <iostream>
#include <unordered_map>
#include <cassert>

using namespace std;

template <class T>
struct node
{
    T value;
    size_t rank;
    size_t size;
    node * parent;

    node(const T & x)
    {
        value = x;
        rank = 0;
        size = 1;
        parent = this;
    }
};

template <class T>
class ds
{
public:

    void make_set(const T & x)
    {
        assert(_data.count(x) == 0);
        _data[x] = new node<T>(x);
    }

    node<T> * find_set(const T & x)
    {
        assert(_data.count(x) != 0);

        if (_data[x] == _data[x]->parent)
            return _data[x];

        return (_data[x]->parent =
            find_set(_data[x]->parent->value));
    }

    bool join_sets(const T & x, const T & y)
    {
        node<T> * rx = find_set(x);
        node<T> * ry = find_set(y);

        if (rx == ry)
            return false;

        if (rx->rank > ry->rank)
        {
            ry->parent = rx;
            rx->size += ry->size;
        }
        else if (rx->rank < ry->rank)
        {
            rx->parent = ry;
            ry->size += rx->size;
        }
        else
        {
            ry->parent = rx;
            rx->rank++;
            rx->size += ry->size;
        }

        return true;
    }

    size_t component_size(const T & x)
    {
        return find_set(x)->size;
    }

private:
    unordered_map<T, node<T>*> _data;
};



int main() {

    size_t n;
    size_t m;

    cin >> n >> m;

    ds<int> d;

    for (size_t i = 1; i <= n; i++) {
        d.make_set(i);
    }

    size_t a, b;
    size_t ncc = n;
    size_t largestcomponentSize = 0;

    for (size_t i = 1; i<=m; i++) {
        cin >> a >> b;
        if (d.join_sets(a, b)) {
            ncc -= 1;
            largestcomponentSize = max(largestcomponentSize, d.component_size(a));
        }

        cout << ncc << " " << largestcomponentSize << endl;
    }




    return 0;
}