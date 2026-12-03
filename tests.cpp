// tests.cpp -- your own tests for HashMap and TreeMap.
//
// Name: Joshua Thinh
// SDSU ID: 133414681
//
// Build and run with sanitizers:   make test
//
// Write tests for every public function, including edge cases. A few
// examples are provided to show the style. You will be asked about your
// tests in your code defense (for example, "which test would catch a
// missing rotation?").

#include <iostream>
#include <string>

#include "HashMap.h"
#include "TreeMap.h"

#include <cmath>
#include <vector>

// ---- Minimal test harness (no external libraries needed) ----
static int g_checks = 0;
static int g_failures = 0;

#define CHECK(expr)                                                     \
    do {                                                                \
        ++g_checks;                                                     \
        if (!(expr)) {                                                  \
            ++g_failures;                                               \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__         \
                      << "  " #expr "\n";                               \
        }                                                               \
    } while (0)

// ---- HashMap tests ----

static void testHashMapEmpty() {
    HashMap<int> m;
    CHECK(m.empty());
    CHECK(m.size() == 0);
    CHECK(!m.contains("anything"));
    CHECK(!m.get("anything").has_value());
}

static void testHashMapPutGet() {
    HashMap<int> m;
    CHECK(m.put("apple", 1));
    CHECK(m.get("apple") == 1);
    CHECK(!m.put("apple", 2));   // replace, not insert
    CHECK(m.get("apple") == 2);
    CHECK(m.size() == 1);
}

// Constructors and instrumentation on an empty table.
// Catches: constructor not creating exactly N buckets; loadFactor using
// integer division; longestChain not returning 0 when empty.
static void testHashMapConstructors() {
    HashMap<int> a;
    CHECK(a.bucketCount() == HashMap<int>::DEFAULT_BUCKETS);
    HashMap<int> b(5);
    CHECK(b.bucketCount() == 5);
    CHECK(b.loadFactor() == 0.0);
    CHECK(b.longestChain() == 0);
    b.put("x", 1);
    CHECK(b.loadFactor() == 1.0 / 5.0);   // would be 0 with integer division
    CHECK(b.longestChain() == 1);
}

// remove: present key, missing key, removing twice, re-inserting.
// Catches: remove returning the wrong bool, size_ not decremented,
// node not actually unlinked, or a freed node still reachable.
static void testHashMapRemove() {
    HashMap<int> m;
    m.put("a", 1);
    m.put("b", 2);
    m.put("c", 3);
    CHECK(m.remove("b"));
    CHECK(!m.contains("b"));
    CHECK(!m.get("b").has_value());
    CHECK(m.size() == 2);
    CHECK(!m.remove("b"));      // already removed
    CHECK(!m.remove("zzz"));    // never present
    CHECK(m.size() == 2);
    CHECK(m.get("a") == 1);
    CHECK(m.get("c") == 3);
    CHECK(m.put("b", 9));       // can insert again after removing
    CHECK(m.get("b") == 9);
}

// Many keys starting from a tiny table, forcing several resizes.
// Catches: rehash losing or duplicating nodes, using the old bucket count
// in rehash, never resizing (load factor above 2.0), size_ changing in rehash.
static void testHashMapManyKeysAndResize() {
    HashMap<int> m(4);
    const int n = 2000;
    bool loadOk = true;
    for (int i = 0; i < n; i++) {
        m.put("key" + std::to_string(i), i);
        if (m.loadFactor() > 2.0) loadOk = false;   // checked after EVERY put
    }
    CHECK(loadOk);
    CHECK(m.size() == static_cast<std::size_t>(n));
    CHECK(m.bucketCount() > 4);

    bool allFound = true;
    for (int i = 0; i < n; i++) {
        if (m.get("key" + std::to_string(i)) != i) allFound = false;
    }
    CHECK(allFound);
    CHECK(m.longestChain() >= 1);
    CHECK(m.longestChain() <= m.size());
}

// Remove half, then the rest, from a big table. With many keys per bucket,
// this removes heads, middles, and tails of chains.
// Catches: the prev == nullptr (head) case being wrong, broken relinking,
// use-after-free (AddressSanitizer), and remove shrinking the table.
static void testHashMapRemoveMany() {
    HashMap<int> m(1);
    const int n = 500;
    for (int i = 0; i < n; i++) m.put("k" + std::to_string(i), i);
    std::size_t bucketsBefore = m.bucketCount();

    for (int i = 0; i < n; i += 2) CHECK(m.remove("k" + std::to_string(i)));
    CHECK(m.size() == static_cast<std::size_t>(n / 2));
    CHECK(m.bucketCount() == bucketsBefore);       // remove never shrinks

    bool ok = true;
    for (int i = 0; i < n; i++) {
        bool shouldExist = (i % 2 == 1);
        if (m.contains("k" + std::to_string(i)) != shouldExist) ok = false;
    }
    CHECK(ok);

    for (int i = 1; i < n; i += 2) m.remove("k" + std::to_string(i));
    CHECK(m.empty());
    CHECK(m.longestChain() == 0);
}

// hashString is deterministic and depends on character order.
// Catches: a hash that just sums characters (anagrams would collide).
static void testHashString() {
    CHECK(HashMap<int>::hashString("abc") == HashMap<int>::hashString("abc"));
    CHECK(HashMap<int>::hashString("abc") != HashMap<int>::hashString("cba"));
    CHECK(HashMap<int>::hashString("") == HashMap<int>::hashString(""));
}

// ---- TreeMap tests ----

static void testTreeMapEmpty() {
    TreeMap<int, int> t;
    CHECK(t.empty());
    CHECK(t.height() == -1);
    CHECK(!t.floorKey(5).has_value());
    CHECK(t.keys().empty());
}

// One node: height 0, floorKey on both sides.
// Catches: height counting nodes instead of edges.
static void testTreeMapOneNode() {
    TreeMap<int, int> t;
    CHECK(t.put(5, 50));
    CHECK(t.height() == 0);
    CHECK(t.size() == 1);
    CHECK(t.floorKey(5) == 5);
    CHECK(t.floorKey(100) == 5);
    CHECK(!t.floorKey(4).has_value());
}

// put / get / contains / replace.
// Catches: put returning the wrong bool, replace changing size,
// get failing to go left or right correctly.
static void testTreeMapPutGet() {
    TreeMap<int, std::string> t;
    CHECK(t.put(20, "a"));
    CHECK(t.put(10, "b"));
    CHECK(t.put(30, "c"));
    CHECK(t.size() == 3);
    CHECK(!t.empty());
    CHECK(t.get(10) == "b");
    CHECK(t.get(30) == "c");
    CHECK(!t.get(99).has_value());
    CHECK(t.contains(20));
    CHECK(!t.contains(99));
    CHECK(!t.put(10, "z"));     // replace
    CHECK(t.get(10) == "z");
    CHECK(t.size() == 3);
}

// keys() returns ascending order after inserting out of order.
// Catches: pre-order or post-order traversal instead of in-order.
static void testTreeMapKeysSorted() {
    TreeMap<int, int> t;
    int input[] = {50, 20, 80, 10, 30, 70, 90, 60, 40};
    for (int k : input) t.put(k, k);
    std::vector<int> expected = {10, 20, 30, 40, 50, 60, 70, 80, 90};
    CHECK(t.keys() == expected);
}

// floorKey: exact match, between keys, below the smallest, above the largest.
// Catches: excluding exact matches (< instead of <=), going the wrong direction,
// returning a key that's too big.
static void testTreeMapFloorKey() {
    TreeMap<int, int> t;
    t.put(20, 0);
    t.put(10, 0);
    t.put(40, 0);
    t.put(30, 0);
    CHECK(t.floorKey(10) == 10);        // exact, smallest
    CHECK(t.floorKey(25) == 20);        // between
    CHECK(t.floorKey(39) == 30);        // between
    CHECK(t.floorKey(40) == 40);        // exact, largest
    CHECK(t.floorKey(100) == 40);       // above largest
    CHECK(!t.floorKey(5).has_value());  // below smallest
}

// Ascending inserts: the case that breaks an unbalanced BST.
// Catches: missing or wrong rotateLeft / flipColors (height would be n - 1).
static void testTreeMapSortedHeight() {
    TreeMap<int, int> t;
    const int n = 1000;
    for (int i = 0; i < n; i++) t.put(i, i);
    CHECK(t.size() == static_cast<std::size_t>(n));
    CHECK(t.height() <= 2 * std::log2(n + 1));
    std::vector<int> k = t.keys();
    CHECK(k.front() == 0);
    CHECK(k.back() == n - 1);
}

// Descending inserts: every new key goes LEFT.
// Catches: a missing or wrong rotateRight (rule 2: two reds on the left).
// Ascending inserts alone would NOT catch this.
static void testTreeMapReverseHeight() {
    TreeMap<int, int> t;
    const int n = 1000;
    for (int i = n - 1; i >= 0; i--) t.put(i, i);
    CHECK(t.height() <= 2 * std::log2(n + 1));
    CHECK(t.floorKey(500) == 500);
}

// Mixed order (a permutation of 0..1008, since 1009 is prime).
// Catches: bugs that only show up when left and right inserts mix,
// like the rule 2 bug found in E3.
static void testTreeMapMixedHeight() {
    TreeMap<int, int> t;
    const int n = 1009;
    for (int i = 0; i < n; i++) t.put((i * 7919) % n, i);
    CHECK(t.size() == static_cast<std::size_t>(n));
    CHECK(t.height() <= 2 * std::log2(n + 1));
}

// Replacing values must not change the shape.
// Catches: running extra rotations or recoloring on a replace.
static void testTreeMapReplaceKeepsShape() {
    TreeMap<int, int> t;
    for (int i = 0; i < 100; i++) t.put(i, i);
    int h = t.height();
    std::vector<int> before = t.keys();
    for (int i = 0; i < 100; i++) CHECK(!t.put(i, -i));
    CHECK(t.height() == h);
    CHECK(t.keys() == before);
    CHECK(t.size() == 100);
    CHECK(t.get(42) == -42);
}

// String keys: the TreeMap is a template, so check another key type.
static void testTreeMapStringKeys() {
    TreeMap<std::string, int> t;
    t.put("pear", 1);
    t.put("apple", 2);
    t.put("fig", 3);
    std::vector<std::string> expected = {"apple", "fig", "pear"};
    CHECK(t.keys() == expected);
    CHECK(t.floorKey("banana") == "apple");
    CHECK(!t.floorKey("aaa").has_value());
}

static void testTreeMapHandTrace() {
    TreeMap<int, int> t;
    int input[] = {41, 38, 31, 12, 19, 8, 45, 50, 47};
    for (int k : input) t.put(k, k);
    std::vector<int> expected = {8, 12, 19, 31, 38, 41, 45, 47, 50};
    CHECK(t.keys() == expected);
    CHECK(t.height() == 3);
}

int main() {
    testHashMapEmpty();
    testHashMapPutGet();
    testHashMapConstructors();
    testHashMapRemove();
    testHashMapManyKeysAndResize();
    testHashMapRemoveMany();
    testHashString();

    testTreeMapEmpty();
    testTreeMapOneNode();
    testTreeMapPutGet();
    testTreeMapKeysSorted();
    testTreeMapFloorKey();
    testTreeMapSortedHeight();
    testTreeMapReverseHeight();
    testTreeMapMixedHeight();
    testTreeMapReplaceKeepsShape();
    testTreeMapStringKeys();
    testTreeMapHandTrace();

    std::cout << (g_checks - g_failures) << " / " << g_checks
              << " checks passed\n";
    return g_failures == 0 ? 0 : 1;
}