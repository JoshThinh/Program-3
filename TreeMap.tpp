// TreeMap.tpp -- implementation of TreeMap<K, V>. Included at the end of TreeMap.h.
//
// Name: Joshua Thinh
// SDSU ID: 133414681
// LLRB
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation. Most of these are easiest to
// write with recursive private helpers that you declare in TreeMap.h.

#include <stdexcept>

template <std::totally_ordered K, class V>
void TreeMap<K, V>::clear(Node* n){
    if (n == nullptr) return;
    clear (n -> left);
    clear (n -> right);
    delete n;
}
template <std::totally_ordered K, class V>
TreeMap<K, V>::~TreeMap() {
    // TODO
    clear(root_);
}
template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node* TreeMap<K, V>::insert(Node* n, const K& key, const V& value) {
    if (n == nullptr) {
        Node* newNode = new Node{ key, value, Color:: Red, nullptr, nullptr };
        size_++;
        return newNode;
    }
    if (n -> key > key) {
        n -> left = insert(n-> left, key, value);
    } else if (n -> key < key) {
        n -> right = insert (n -> right, key, value);
    } else {
        n -> value = value;
    }
    if (!isRed(n -> left) && isRed(n -> right)) n = rotateLeft(n);
    if (isRed(n -> left) && isRed(n->left->left)) n = rotateRight(n);
    if (isRed(n->left) && isRed(n->right)) flipColors(n);
    return n;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::put(const K& key, const V& value) {
    // TODO
    std::size_t tmpSize = size_;
    root_ = insert(root_, key, value);
    root_ -> color = Color::Black;
    if (size_ > tmpSize){
        return true;
    } else{
        return false;
    }
}

template <std::totally_ordered K, class V>
std::optional<V> TreeMap<K, V>::get(const K& key) const {
    // TODO
    Node* curr = root_;
    while (curr != nullptr){
        if (key == curr->key){
            return curr -> value;
        } else if (key < curr -> key){
            curr = curr -> left;
        } else {
            curr = curr -> right;
        }
    }
    return std::nullopt;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::contains(const K& key) const {
    // TODO
    return get(key) != std::nullopt;
}

template <std::totally_ordered K, class V>
std::size_t TreeMap<K, V>::size() const {
    return size_;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::empty() const {
    return size_ == 0;
}

template <std::totally_ordered K, class V>
int TreeMap<K, V>:: height(Node* n) const{
    if (n == nullptr) return -1;
    return 1 + std::max(height(n-> left), height(n-> right));
}

template <std::totally_ordered K, class V>
int TreeMap<K, V>::height() const {
    // TODO
    return height(root_);
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::getKeys(Node* n, std::vector<K>& out) const{
    if (n == nullptr) return;
    getKeys(n -> left, out);
    out.push_back(n -> key);
    getKeys(n -> right, out);
}

template <std::totally_ordered K, class V>
std::optional<K> TreeMap<K, V>::floorKey(const K& key) const {
    // TODO
    std::optional<K> biggestValue;
    Node* curr = root_;
    while (curr != nullptr){
        if (key >= curr -> key){
            biggestValue = curr-> key;
            curr = curr -> right;
        } else {
            curr = curr -> left;
        }
    }
    return biggestValue;
}

template <std::totally_ordered K, class V>
std::vector<K> TreeMap<K, V>::keys() const {
    // TODO
    std::vector<K> totalKeys;
    getKeys(root_, totalKeys);
    return totalKeys;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::isRed(Node* n) const{
    if (n == nullptr) return false;
    return n -> color == Color::Red;
}

template <std::totally_ordered K, class V>
typename TreeMap<K,V>::Node* TreeMap<K,V>::rotateLeft(Node* h) {
    Node* x = h -> right;
    x -> color = h-> color;
    h -> color = Color::Red;
    h -> right = x -> left;
    x -> left = h;
    return x;
}

template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node* TreeMap<K, V>::rotateRight(Node* h) {
    Node* x = h -> left;
    x -> color = h -> color;
    h -> color = Color::Red;
    h -> left = x -> right;
    x -> right = h;
    return x;
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::flipColors(Node* h) {
    Node* x = h -> left;
    Node* y = h -> right;
    x -> color = h -> color;
    y -> color = h -> color;
    if (isRed(h)){
        h -> color = Color::Black;
    } else{
        h -> color = Color::Red;
    }
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::remove(const K& key) {
    // EXTRA CREDIT. Leave this stub unchanged if you do not attempt it.
    (void)key;
    throw std::logic_error("TreeMap::remove not implemented");
}
