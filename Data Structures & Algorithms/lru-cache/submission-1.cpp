class LRUCache {
private:
    struct Node{
        int key, val;
        Node* prev;
        Node* next;
        Node(int k, int v) : key(k), val(v), prev(NULL), next(NULL){}
    };

    int cap;
    unordered_map<int, Node*> cache;
    Node* head;
    Node* tail;

    void remove(Node* node){
        Node* prevNode = node->prev;
        Node* nextNode = node->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode;

    }

    void insertAtFront(Node* node){
        Node* firstReal = head->next;
        node->next = firstReal;
        node->prev = head;
        head->next = node;
        firstReal->prev = node;
    }
public:
    LRUCache(int capacity) {
        cap = capacity;
        head = new Node(-1,-1);
        tail = new Node(-1,-1);
        head->next = tail;
        tail->prev = head;
    }
    int get(int key) {
        if(cache.find(key)==cache.end()) return -1;

        Node* node = cache[key];
        remove(node);
        insertAtFront(node);
        return node->val;
    }
    
    void put(int key, int value) {
        if(cache.find(key)!=cache.end()){
            Node* node = cache[key];
            node->val = value;
            remove(node);
            insertAtFront(node);
            return;
        }

        if(cache.size()== cap){
            Node* lru = tail->prev;
            remove(lru);
            cache.erase(lru->key);
            delete lru;
        }

        Node* newNode = new Node(key,value);
        cache[key] = newNode;
        insertAtFront(newNode);
    }
};
