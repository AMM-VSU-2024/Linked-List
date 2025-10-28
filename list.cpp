#include <iostream>

using namespace std;

class LinkedList {
private : 
    struct LinkedListNode {
        int value;
        LinkedListNode* prev;
        LinkedListNode* next;
        LinkedListNode() : value(), prev(nullptr), next(nullptr) {}
        LinkedListNode(int value) : value(value), prev(nullptr), next(nullptr) {}
        LinkedListNode(int value, LinkedListNode* prev, LinkedListNode* next) : value(value), prev(prev), next(next) {}
    };
    LinkedListNode* head;
    LinkedListNode* tail;
public :
    LinkedList() : head(nullptr), tail(nullptr) {}
    LinkedList(int value) {
        this->tail = this->head = new LinkedListNode(value);
    }
    LinkedList(initializer_list<int> values) {
        for (auto value : values) {
            addToTail(value);
        }
    }

    bool isEmpty() {
        return this->head == nullptr;
    }

    void print() {
        if (isEmpty()) {
            cout << "{}";
            return;
        }
        cout << "{";
        auto current = head;
        while (current) {
            cout << current->value;
            if (current->next)
                cout << "->";
            current = current->next;
        }
        cout << "}" << endl;
    }

    void reverse_print() {
        if (isEmpty()) {
            cout << "{}";
            return;
        }
        cout << "{";
        auto current = tail;
        while (current) {
            cout << current->value;
            if (current->prev)
                cout << "<-";
            current = current->prev;
        }
        cout << "}" << endl;
    }

    void addToHead(int value) {
        auto newHead = new LinkedListNode(value, nullptr, this->head);
        if (!isEmpty())
            this->head->prev = newHead;
        this->head = newHead;
        if (!this->tail)
            this->tail = this->head;
    }

    void addToTail(int value) {
        if (isEmpty()) {
            addToHead(value);
            return;
        }
        auto newTail = new LinkedListNode(value, this->tail, nullptr);
        if (!this->head->next)
            this->head->next = newTail;
        this->tail->next = newTail;
        this->tail = newTail;
    }

    int peekHead() {
        return !isEmpty() ? this->head->value : throw exception();
    }

    int peekTail() {
        return !isEmpty() ? this->tail->value : throw exception();
    }

    void deleteFromHead() {
        if (isEmpty())
            return;
        auto oldHead = this->head;
        if (!this->head->next) {
            this->head = this->tail = nullptr;
            delete oldHead;
            return;
        }
        this->head = this->head->next;
        this->head->prev = nullptr;
        delete oldHead;
    }

    void deleteFromTail() {
        if (isEmpty())
            return;
        auto oldTail = this->tail;
        if (!this->head->next) {
            this->head = this->tail = nullptr;
            delete oldTail;
            return;
        }
        this->tail = this->tail->prev;
        this->tail->next = nullptr;
        delete oldTail;
    }

    void clear() {
        if (isEmpty())
            return; 
        while (!isEmpty())
            deleteFromHead();
    }

    ~LinkedList() {
        clear();
    }
};

int main()
{

    std::cout << std::endl << std::endl;
}