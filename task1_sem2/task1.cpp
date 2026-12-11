#include <iostream>
#include <memory>
#include <utility>
#include <stdexcept>
using namespace std;

template <typename T>
class ForwardList {
private:
    struct Node {
        T value;
        unique_ptr<Node> next;

        explicit Node(const T& value) : value(value) {
        }
    };

    unique_ptr<Node> head;

public:
    void pushFront(const T& value) {
        auto node = make_unique<Node>(value);
        node->next = move(head);
        head = move(node);
    }

    void popFront() {
        if (!empty()) {
            auto oldHead = move(head);
            head = move(oldHead->next);
        }
    }

    bool empty() const {
        return head == nullptr;
    }

    const T& front() const {
        if (empty()) {
            throw out_of_range("List is empty");
        }

        return head->value;
    }
};

int main() {
    ForwardList<int> list;

    cout << boolalpha;
    cout << "Empty: " << list.empty() << endl;

    list.pushFront(10);
    list.pushFront(20);
    list.pushFront(30);

    cout << "First: " << list.front() << endl;

    list.popFront();

    cout << "After pop: " << list.front() << endl;

    list.pushFront(40);

    cout << "List: ";

    while (!list.empty()) {
        cout << list.front() << " ";
        list.popFront();
    }

    cout << endl;
    cout << "Empty: " << list.empty() << endl;

    return 0;
}