
class LRUCache {
private:
    struct Node {
        int key, value;
        Node* prev;
        Node* next;

        Node(int k, int v) {
            key = k;
            value = v;
            prev = nullptr;
            next = nullptr;
        }
    };

    unordered_map<int, Node*> mp;

    Node* head;
    Node* tail;
    int capacity;

    // Remove a node from the list
    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    // Insert node right after head
    void insertAtHead(Node* node) {
        node->next = head->next;
        node->prev = head;

        head->next->prev = node;
        head->next = node;
    }

public:
    LRUCache(int capacity) {
        this->capacity = capacity;

        head = new Node(-1, -1);
        tail = new Node(-1, -1);

        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        if (mp.find(key) == mp.end()) {
            return -1;
        }

        Node* node = mp[key];

        // Mark as recently used
        removeNode(node);
        insertAtHead(node);

        return node->value;
    }

    void put(int key, int value) {

        // If key already exists
        if (mp.find(key) != mp.end()) {
            Node* node = mp[key];

            node->value = value;

            removeNode(node);
            insertAtHead(node);

            return;
        }

        // If cache is full
        if (mp.size() == capacity) {
            Node* lru = tail->prev;

            mp.erase(lru->key);
            removeNode(lru);

            delete lru;
        }

        // Create and insert new node
        Node* node = new Node(key, value);

        mp[key] = node;
        insertAtHead(node);
    }
};

