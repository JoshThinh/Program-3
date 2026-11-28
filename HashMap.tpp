// HashMap.tpp -- implementation of HashMap<V>. Included at the end of HashMap.h.
//
// Name: Joshua Thinh
// SDSU ID: 133414681
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation.

template <class V>
HashMap<V>::HashMap() : HashMap(DEFAULT_BUCKETS) {}

template <class V>
HashMap<V>::HashMap(std::size_t initialBuckets) {
    // TODO
    buckets_.resize(initialBuckets, nullptr);
}

template <class V>
HashMap<V>::~HashMap() {
    // TODO
    for (int i = 0; i < buckets_.size(); i++){
        Node* curr = buckets_[i];
        while (curr != nullptr){
            Node* nxt = curr -> next;
            delete curr;
            curr = nxt;
        }

    }
}

template <class V>
bool HashMap<V>::put(const std::string& key, const V& value) {
    // TODO
    std::size_t index = hashString(key) % bucketCount();
    Node* curr = buckets_[index];
    while(curr != nullptr){
        if (curr -> key == key){
            curr -> value = value;
            return false;
        }
        curr = curr -> next;
    }
}

template <class V>
std::optional<V> HashMap<V>::get(const std::string& key) const {
    // TODO
    (void)key;
    return std::nullopt;
}

template <class V>
bool HashMap<V>::contains(const std::string& key) const {
    // TODO
    (void)key;
    return false;
}

template <class V>
bool HashMap<V>::remove(const std::string& key) {
    // TODO
    (void)key;
    return false;
}

template <class V>
std::size_t HashMap<V>::size() const {
    return size_;
}

template <class V>
bool HashMap<V>::empty() const {
    return size_ == 0;
}

template <class V>
std::size_t HashMap<V>::bucketCount() const {
    return buckets_.size();
}

template <class V>
double HashMap<V>::loadFactor() const {
    // TODO
    return 0.0;
}

template <class V>
std::size_t HashMap<V>::longestChain() const {
    // TODO
    return 0;
}

template <class V>
std::size_t HashMap<V>::hashString(const std::string& s) {
    // TODO: design your own hash function. Do not call std::hash.
    // Justify your choice in your report.
    // polynomial hash equation 
    std::size_t h = 0;
    for (std::size_t i = 0; i < s.size(); i++){
        std::size_t letter = static_cast<unsigned char>(s[i]);
        h = h * 31 + letter;
    }
    return h;
}

template <class V>
void HashMap<V>::rehash(std::size_t newBucketCount) {
    // TODO
    (void)newBucketCount;
}
