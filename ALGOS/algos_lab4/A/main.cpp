#include <iostream>

struct Node{
    int data;
    Node* next;
};


int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;

    Node* head = nullptr;
    Node* tail = nullptr;

    char op;
    for (int i = 0; i < N; i++){
        std::cin >> op;
        if (op == '+'){
            int x;
            std::cin >> x;
            Node* newNode = new Node{x , nullptr};
            if (tail == nullptr){
                head = tail = newNode;
            } else {
                tail->next =newNode;
                tail = newNode;
            }
        } else if (op == '-'){
            Node* temp = head;
            std::cout << temp->data << '\n';
            head = head->next;
            if (head == nullptr){
                tail = nullptr;
            }
            delete temp;
        }
    }

    while (head != nullptr){
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    return 0;
}