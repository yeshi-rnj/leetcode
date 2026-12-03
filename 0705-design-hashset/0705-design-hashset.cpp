class MyHashSet {
    static const int SIZE = 769;
    vector<list<int>> buckets;
public:
    MyHashSet() : buckets(SIZE) {}

    void add(int key) {
        auto &b = buckets[key % SIZE];
        for (int x : b)
            if (x == key) return;
        b.push_back(key);
    }
    void remove(int key) {
        buckets[key % SIZE].remove(key);
    }
    bool contains(int key) {
        for (int x : buckets[key % SIZE])
            if (x == key) return true;
        return false;
    }
};

/**
 * Your MyHashSet object will be instantiated and called as such:
 * MyHashSet* obj = new MyHashSet();
 * obj->add(key);
 * obj->remove(key);
 * bool param_3 = obj->contains(key);
 */