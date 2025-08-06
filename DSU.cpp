class DSU {
    vector<int> parent, rank, size;
    int components;

public:
    DSU(int n) {
        parent.resize(n);
        rank.assign(n, 0);
        size.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);
        components = n;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    // 1. Union without optimization
    bool unite_basic(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        parent[y] = x;
        components--;
        return true;
    }

    // 2. Union by rank 
    bool unite_by_rank(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;

        if (rank[x] < rank[y]) {
            parent[x] = y;
        } else if (rank[x] > rank[y]) {
            parent[y] = x;
        } else {
            parent[y] = x;
            rank[x]++;
        }
        components--;
        return true;
    }

    // 3. Union by size 
    bool unite_by_size(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;

        if (size[x] < size[y]) swap(x, y);
        parent[y] = x;
        size[x] += size[y];
        components--;
        return true;
    }

    // Are x and y in the same component?
    bool same(int x, int y) {
        return find(x) == find(y);
    }

    // Number of connected components
    int countComponents() const {
        return components;
    }

    // Size of the component containing x
    int getSize(int x) {
        return size[find(x)];
    }
};