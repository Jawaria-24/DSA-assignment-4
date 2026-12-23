#include <iostream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <queue>
#include <vector>
#include <functional>
using namespace std;

const int N = 7;
const int TABLE_SIZE = 14;

string places[N] = {
    "The University of Haripur",
    "Al-Ghazali Central Library",
    "Hakim Abdus Salam Library",
    "Committee Chowk",
    "Haripur Railway Station",
    "DHQ Hospital Haripur",
    "Daewoo Bus Terminal Haripur"
};

// Alphabetical order of the location names: Al-Ghazali, Committee,
// Daewoo, DHQ, Hakim, Railway Station, University.
int alphaOrder[N] = {1, 3, 6, 5, 2, 4, 0};

int hashFunction(const string& key) {
    int sum = 0;
    for (unsigned char ch : key) sum += ch;
    return (sum + 18) % TABLE_SIZE;
}

// ---------------- SEPARATE CHAINING ----------------
class ChainingHash {
    struct Node {
        string key;
        Node* next;
        Node(const string& value) : key(value), next(nullptr) {}
    };
    Node* table[TABLE_SIZE]{};

public:
    void insert(const string& key) {
        int index = hashFunction(key);
        Node* node = new Node(key);
        if (table[index] == nullptr) table[index] = node;
        else {
            Node* current = table[index];
            while (current->next != nullptr) current = current->next;
            current->next = node;
        }
    }

    bool search(const string& key) const {
        Node* current = table[hashFunction(key)];
        while (current != nullptr) {
            if (current->key == key) return true;
            current = current->next;
        }
        return false;
    }

    bool remove(const string& key) {
        int index = hashFunction(key);
        Node* current = table[index];
        Node* previous = nullptr;
        while (current != nullptr) {
            if (current->key == key) {
                if (previous == nullptr) table[index] = current->next;
                else previous->next = current->next;
                delete current;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    void display() const {
        cout << "\nSEPARATE CHAINING TABLE\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            cout << setw(2) << i << " : ";
            Node* current = table[i];
            while (current != nullptr) {
                cout << "[" << current->key << "] -> ";
                current = current->next;
            }
            cout << "NULL\n";
        }
    }

    ~ChainingHash() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            while (table[i] != nullptr) {
                Node* temp = table[i];
                table[i] = table[i]->next;
                delete temp;
            }
        }
    }
};

// ---------------- LINEAR PROBING ----------------
class LinearProbing {
    string table[TABLE_SIZE];
    int itemCount = 0;
    int collisionCount = 0;

public:
    bool insert(const string& key) {
        int start = hashFunction(key);
        for (int step = 0; step < TABLE_SIZE; ++step) {
            int index = (start + step) % TABLE_SIZE;
            if (table[index].empty()) {
                table[index] = key;
                ++itemCount;
                return true;
            }
            ++collisionCount;
        }
        return false;
    }

    bool search(const string& key) const {
        int start = hashFunction(key);
        for (int step = 0; step < TABLE_SIZE; ++step) {
            int index = (start + step) % TABLE_SIZE;
            if (table[index].empty()) return false;
            if (table[index] == key) return true;
        }
        return false;
    }

    bool remove(const string& key) {
        string remaining[TABLE_SIZE];
        int count = 0;
        bool found = false;

        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (!table[i].empty()) {
                if (table[i] == key) found = true;
                else remaining[count++] = table[i];
            }
        }

        if (!found) return false;

        for (int i = 0; i < TABLE_SIZE; ++i) table[i].clear();
        itemCount = 0;

        for (int i = 0; i < count; ++i) {
            int start = hashFunction(remaining[i]);
            for (int step = 0; step < TABLE_SIZE; ++step) {
                int index = (start + step) % TABLE_SIZE;
                if (table[index].empty()) {
                    table[index] = remaining[i];
                    ++itemCount;
                    break;
                }
            }
        }
        return true;
    }

    void display() const {
        cout << "\nLINEAR PROBING TABLE\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            cout << setw(2) << i << " : "
                 << (table[i].empty() ? "EMPTY" : table[i]) << "\n";
        }
        cout << "Items = " << itemCount << "/" << TABLE_SIZE << "\n";
        cout << "Load factor = " << fixed << setprecision(2)
             << static_cast<double>(itemCount) / TABLE_SIZE << "\n";
        cout << "Collision count during insertion = " << collisionCount << "\n";
    }
};

// ---------------- BINARY SEARCH TREE ----------------
class BST {
    struct Node {
        int key;
        Node* left;
        Node* right;
        Node(int value) : key(value), left(nullptr), right(nullptr) {}
    };
    Node* root = nullptr;

    Node* insertNode(Node* node, int key) {
        if (node == nullptr) return new Node(key);
        if (key < node->key) node->left = insertNode(node->left, key);
        else if (key > node->key) node->right = insertNode(node->right, key);
        return node;
    }

    void inorder(Node* node) const {
        if (!node) return;
        inorder(node->left); cout << node->key << " "; inorder(node->right);
    }
    void preorder(Node* node) const {
        if (!node) return;
        cout << node->key << " "; preorder(node->left); preorder(node->right);
    }
    void postorder(Node* node) const {
        if (!node) return;
        postorder(node->left); postorder(node->right); cout << node->key << " ";
    }
    int height(Node* node) const {
        if (!node) return -1;
        return 1 + max(height(node->left), height(node->right));
    }
    Node* minimumNode(Node* node) const {
        while (node && node->left) node = node->left;
        return node;
    }
    bool searchNode(Node* node, int key) const {
        if (!node) return false;
        if (node->key == key) return true;
        if (key < node->key) return searchNode(node->left, key);
        return searchNode(node->right, key);
    }
    Node* deleteNode(Node* node, int key) {
        if (!node) return nullptr;
        if (key < node->key) node->left = deleteNode(node->left, key);
        else if (key > node->key) node->right = deleteNode(node->right, key);
        else {
            if (!node->left) {
                Node* rightChild = node->right;
                delete node;
                return rightChild;
            }
            if (!node->right) {
                Node* leftChild = node->left;
                delete node;
                return leftChild;
            }
            Node* successor = minimumNode(node->right);
            node->key = successor->key;
            node->right = deleteNode(node->right, successor->key);
        }
        return node;
    }
    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    void insert(int key) { root = insertNode(root, key); }
    void showTraversals() const {
        cout << "Inorder   : "; inorder(root);
        cout << "\nPreorder  : "; preorder(root);
        cout << "\nPostorder : "; postorder(root);
        cout << "\n";
    }
    int getHeight() const { return height(root); }
    int getMinimum() const {
        Node* node = minimumNode(root);
        return node ? node->key : -1;
    }
    bool search(int key) const { return searchNode(root, key); }
    void remove(int key) { root = deleteNode(root, key); }
    ~BST() { destroy(root); }
};

// ---------------- WEIGHTED UNDIRECTED GRAPH ----------------
class Graph {
    int adj[N][N]{};

public:
    void addEdge(int u, int v, int weight) {
        adj[u][v] = weight;
        adj[v][u] = weight;
    }

    void display() const {
        cout << "\nGRAPH ADJACENCY LIST\n";
        for (int u = 0; u < N; ++u) {
            cout << u << " (" << places[u] << ") : ";
            for (int v = 0; v < N; ++v) {
                if (adj[u][v] > 0)
                    cout << v << " [" << adj[u][v] << " km]  ";
            }
            cout << "\n";
        }
    }

    void bfs(int start) const {
        bool visited[N]{};
        queue<int> q;
        visited[start] = true;
        q.push(start);

        cout << "BFS order: ";
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << u << " ";
            for (int k = 0; k < N; ++k) {
                int v = alphaOrder[k];
                if (adj[u][v] > 0 && !visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        cout << "\n";
    }

    void dfsVisit(int u, bool visited[]) const {
        visited[u] = true;
        cout << u << " ";
        for (int k = 0; k < N; ++k) {
            int v = alphaOrder[k];
            if (adj[u][v] > 0 && !visited[v])
                dfsVisit(v, visited);
        }
    }

    void dfs(int start) const {
        bool visited[N]{};
        cout << "DFS order: ";
        dfsVisit(start, visited);
        cout << "\n";
    }

    void dijkstra(int source, int destination) const {
        const int INF = numeric_limits<int>::max() / 4;
        int distance[N], parent[N];
        bool finalized[N]{};

        for (int i = 0; i < N; ++i) {
            distance[i] = INF;
            parent[i] = -1;
        }

        // priority_queue with greater<> acts as a MIN-HEAP.
        priority_queue<pair<int,int>,
                       vector<pair<int,int>>,
                       greater<pair<int,int>>> minHeap;

        distance[source] = 0;
        minHeap.push({0, source});

        cout << "\nDIJKSTRA / MIN-HEAP PROCESS\n";
        int extractionShown = 0;

        while (!minHeap.empty()) {
            pair<int,int> current = minHeap.top();
            minHeap.pop();

            int currentDistance = current.first;
            int u = current.second;

            if (finalized[u]) continue;
            finalized[u] = true;

            if (extractionShown < 5) {
                cout << "Extracted from min-heap: (distance="
                     << currentDistance << ", vertex=" << u << ")\n";
                ++extractionShown;
            }

            for (int v = 0; v < N; ++v) {
                if (adj[u][v] > 0 && !finalized[v]) {
                    int newDistance = currentDistance + adj[u][v];
                    if (newDistance < distance[v]) {
                        distance[v] = newDistance;
                        parent[v] = u;
                        minHeap.push({newDistance, v});
                    }
                }
            }
        }

        cout << "Shortest distance from " << source << " to "
             << destination << " = ";
        if (distance[destination] == INF) {
            cout << "No route found.\n";
            return;
        }
        cout << distance[destination] << " km\n";

        int path[N], length = 0;
        for (int v = destination; v != -1; v = parent[v])
            path[length++] = v;

        cout << "Shortest path: ";
        for (int i = length - 1; i >= 0; --i) {
            cout << path[i];
            if (i > 0) cout << " -> ";
        }
        cout << "\n";
    }
};

// ---------------- TOPOLOGICAL SORT ----------------
bool topologicalSort(int n, int adj[6][6]) {
    int indegree[6]{};

    for (int u = 0; u < n; ++u)
        for (int v = 0; v < n; ++v)
            if (adj[u][v]) ++indegree[v];

    queue<int> q;
    for (int i = 0; i < n; ++i)
        if (indegree[i] == 0) q.push(i);

    int order[6], count = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order[count++] = u;

        for (int v = 0; v < n; ++v) {
            if (adj[u][v]) {
                --indegree[v];
                if (indegree[v] == 0) q.push(v);
            }
        }
    }

    if (count != n) {
        cout << "Cycle detected. Topological sorting is not possible.\n";
        return false;
    }

    cout << "Topological order: ";
    for (int i = 0; i < count; ++i) cout << order[i] << " ";
    cout << "\n";
    return true;
}

int main() {
    cout << "===============================================\n";
    cout << " ASSIGNMENT 4 - INFORMATION & NAVIGATION SYSTEM\n";
    cout << " Student: Jawaria | Roll No: F24-0618\n";
    cout << "===============================================\n";

    // 1. HASHING
    string keys[10] = {
        "Home of Jawaria",
        "University of Haripur",
        "Al-Ghazali Central Library",
        "DHQ Hospital Haripur",
        "Hakim Abdus Salam Library",
        "Committee Chowk",
        "Haripur Railway Station",
        "Daewoo Bus Terminal Haripur",
        "Civil Hospital Haripur",
        "Municipal Library Haripur"
    };

    cout << "\n========== PART 1: HASHING ==========\n";
    ChainingHash chaining;
    LinearProbing probing;

    for (const string& key : keys) {
        chaining.insert(key);
        probing.insert(key);
    }

    chaining.display();
    probing.display();

    cout << "\nSearch University of Haripur: "
         << (chaining.search(keys[1]) ? "FOUND" : "NOT FOUND") << "\n";
    cout << "Search Unknown Place: "
         << (chaining.search("Unknown Place") ? "FOUND" : "NOT FOUND") << "\n";
    cout << "Delete Civil Hospital (Chaining): "
         << (chaining.remove(keys[8]) ? "DELETED" : "NOT FOUND") << "\n";
    cout << "Delete Civil Hospital (Linear Probing): "
         << (probing.remove(keys[8]) ? "DELETED" : "NOT FOUND") << "\n";

    // 2. BST
    cout << "\n========== PART 2: BINARY SEARCH TREE ==========\n";
    BST tree;
    int bstKeys[10];

    for (int i = 0; i < 10; ++i) {
        bstKeys[i] = (18 + 13 * i) % 100;
        tree.insert(bstKeys[i]);
    }

    cout << "Inserted keys: ";
    for (int value : bstKeys) cout << value << " ";
    cout << "\n";
    tree.showTraversals();
    cout << "Height in edges: " << tree.getHeight() << "\n";
    cout << "Minimum key: " << tree.getMinimum() << "\n";
    cout << "Search 83: " << (tree.search(83) ? "FOUND" : "NOT FOUND") << "\n";
    tree.remove(18);
    cout << "Traversals after deleting root key 18:\n";
    tree.showTraversals();

    // 3. GRAPH
    cout << "\n========== PART 3: GRAPH / NAVIGATION ==========\n";
    int edges[10][2] = {
        {0,1}, {0,2}, {1,2}, {1,3}, {2,3},
        {2,5}, {3,4}, {3,5}, {4,6}, {5,6}
    };

    Graph graph;
    cout << "Enter 10 positive road distances in kilometres.\n";
    cout << "Use the same travel mode in Google Maps for every route.\n";

    for (int i = 0; i < 10; ++i) {
        int u = edges[i][0];
        int v = edges[i][1];
        int weight;

        cout << "\n" << i + 1 << ". " << u << " (" << places[u]
             << ") <-> " << v << " (" << places[v] << "): ";

        while (!(cin >> weight) || weight <= 0) {
            cout << "Invalid value. Enter a positive whole number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        graph.addEdge(u, v, weight);
    }

    graph.display();

    cout << "\nBFS and DFS starting from vertex 4:\n";
    graph.bfs(4);
    graph.dfs(4);

    // 4. DIJKSTRA
    cout << "\n========== PART 4: DIJKSTRA ==========\n";
    graph.dijkstra(4, 0);

    // 5. TOPOLOGICAL SORT
    cout << "\n========== PART 5: TOPOLOGICAL SORTING ==========\n";
    int dag[6][6]{};
    int dependencies[6][2] = {
        {0,1}, {0,2}, {1,3}, {2,4}, {2,5}, {4,5}
    };

    for (const auto& edge : dependencies)
        dag[edge[0]][edge[1]] = 1;

    cout << "DAG result:\n";
    topologicalSort(6, dag);

    cout << "Adding edge 1 -> 0 to test cycle:\n";
    dag[1][0] = 1;
    topologicalSort(6, dag);

    cout << "\nProgram completed successfully.\n";
    return 0;
}
