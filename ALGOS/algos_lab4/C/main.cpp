    #include <iostream>

    struct Node {
        long long val;
        Node* prev = nullptr;
        Node* next = nullptr;
    };

    int main() {
        std::ios::sync_with_stdio(false);
        std::cin.tie(nullptr);  

        int n, k;
        std::cin >> n >> k;
        const long long MOD = 1LL << 30;

        Node* head = nullptr;
        Node* tail = nullptr;

        for (int i = 0; i < n; ++i) {
            long long a;
            std::cin >> a;
            Node* node = new Node{a, tail, nullptr};
            if (tail != nullptr) {
                tail->next = node;
            } else {
                head = node;
            }
            tail = node;
        }

        if (n == 1) {
            std::cout << 0 << '\n';
            delete head;
            return 0;
        }

        for (int step = 0; step < k; ++step) {
            long long x = head->val;
            long long y = tail->val;

            if (x < y) {
                Node* node = head;
                head = head->next;
                head->prev = nullptr;

                node->val = (x + y) % MOD;
                node->prev = tail;
                node->next = nullptr;
                tail->next = node;
                tail = node;
            } else {
                Node* node = tail;
                tail = tail->prev;
                tail->next = nullptr;

                node->val = ((y - x) % MOD + MOD) % MOD;
                node->next = head;
                node->prev = nullptr;
                head->prev = node;
                head = node;
            }
        }

        for (Node* cur = head; cur != nullptr; ) {
            std::cout << cur->val << (cur->next != nullptr ? ' ' : '\n');
            Node* next_node = cur->next;
            delete cur;
            cur = next_node;
        }

        return 0;
    }