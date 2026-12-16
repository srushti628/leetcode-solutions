class AllOne {
    struct Node {
        int count;
        unordered_set<string> keys;
        Node* prev;
        Node* next;

        Node(int c) {
            count = c;
            prev = next = NULL;
        }
    };

    unordered_map<string, Node*> mp;
    Node* head;
    Node* tail;

    void insertAfter(Node* pos, Node* node) {
        node->next = pos->next;
        node->prev = pos;
        pos->next->prev = node;
        pos->next = node;
    }

    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        delete node;
    }

public:
    AllOne() {
        head = new Node(0);
        tail = new Node(0);
        head->next = tail;
        tail->prev = head;
    }

    void inc(string key) {
        Node* curr;

        if (mp.find(key) == mp.end()) {
            if (head->next == tail || head->next->count != 1) {
                insertAfter(head, new Node(1));
            }

            curr = head->next;
        }
        else {
            curr = mp[key];
            int c = curr->count;

            if (curr->next == tail || curr->next->count != c + 1) {
                insertAfter(curr, new Node(c + 1));
            }

            Node* nextNode = curr->next;
            nextNode->keys.insert(key);
            mp[key] = nextNode;

            curr->keys.erase(key);

            if (curr->keys.empty())
                removeNode(curr);

            return;
        }

        curr->keys.insert(key);
        mp[key] = curr;
    }

    void dec(string key) {
        Node* curr = mp[key];
        int c = curr->count;

        curr->keys.erase(key);

        if (c > 1) {
            if (curr->prev == head || curr->prev->count != c - 1) {
                insertAfter(curr->prev, new Node(c - 1));
            }

            Node* prevNode = curr->prev;
            prevNode->keys.insert(key);
            mp[key] = prevNode;
        }
        else {
            mp.erase(key);
        }

        if (curr->keys.empty())
            removeNode(curr);
    }

    string getMaxKey() {
        if (tail->prev == head)
            return "";

        return *(tail->prev->keys.begin());
    }

    string getMinKey() {
        if (head->next == tail)
            return "";

        return *(head->next->keys.begin());
    }
};
