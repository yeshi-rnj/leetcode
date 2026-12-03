class MyHashMap {
    static const int SIZE = 769;
    vector<list<pair<int,int>>> buckets;
public:
    MyHashMap() : buckets(SIZE) {}

    void put(int key, int value) {
        auto &b = buckets[key % SIZE];
        for (auto &p : b)
            if (p.first == key) { p.second = value; return; }
        b.push_back({key, value});
    }
    int get(int key) {
        for (auto &p : buckets[key % SIZE])
            if (p.first == key) return p.second;
        return -1;
    }
    void remove(int key) {
        auto &b = buckets[key % SIZE];
        for (auto it = b.begin(); it != b.end(); ++it)
            if (it->first == key) { b.erase(it); return; }
    }
};

/**
 * Your MyHashMap object will be instantiated and called as such:
 * MyHashMap* obj = new MyHashMap();
 * obj->put(key,value);
 * int param_2 = obj->get(key);
 * obj->remove(key);
 */