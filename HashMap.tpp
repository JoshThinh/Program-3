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
    for (std::size_t i = 0; i < buckets_.size(); i++){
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
    Node* newNode = new Node{key, value, buckets_[index]};
    buckets_[index] = newNode;
    size_++;
    if (loadFactor() > 1){
        rehash(bucketCount() * 2);
    }
    return true;
}

template <class V>
std::optional<V> HashMap<V>::get(const std::string& key) const {
    // TODO
    std:: size_t index = hashString(key) % bucketCount();
    Node* curr = buckets_[index];
    while (curr != nullptr){
        if (curr -> key == key){
            return curr -> value;
        }
        curr = curr -> next;
    }
    return std::nullopt;
}

template <class V>
bool HashMap<V>::contains(const std::string& key) const {
    // TODO
    return get(key).has_value();
}

template <class V>
bool HashMap<V>::remove(const std::string& key) {
    // TODO
    std::size_t index = hashString(key) % bucketCount();
    Node* prev = nullptr;
    Node* curr = buckets_[index];

    while (curr != nullptr){
        if (curr -> key == key){
            if (prev == nullptr){
            buckets_[index] = curr -> next;
            } else {
            prev -> next = curr -> next;
            }
            delete curr;
            size_--;
            return true;
        }
        prev = curr;
        curr = curr -> next;
    }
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
    return 1.0 * size_ / bucketCount();
}

template <class V>
std::size_t HashMap<V>::longestChain() const {
    // TODO
    std::size_t longestCount = 0;
    for (std:: size_t i = 0; i < bucketCount(); i++){
        std::size_t count = 0;
        Node* curr = buckets_[i];
        while (curr != nullptr){
            count++;
            curr = curr -> next;
        }
        if (count > longestCount){
            longestCount = count;
        }
    }
    return longestCount;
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
    std::vector<Node*> newBucket;
    newBucket.resize(newBucketCount, nullptr);
    for (std::size_t i = 0; i < buckets_.size(); i++) {
        Node* curr = buckets_[i];
        while (curr != nullptr) {
            Node* nxt = curr -> next;
            std::size_t newIndex = hashString(curr->key) % newBucketCount;
            curr -> next = newBucket[newIndex];
            newBucket[newIndex] = curr;
            curr = nxt;
        }
    }
    buckets_ = newBucket;
    
}
