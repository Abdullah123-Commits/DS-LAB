#include <iostream>
#include <stack>
using namespace std;

class QueueUsingStacks {
    stack<int> inStack, outStack;

public:
    void enqueue(int x) {
        inStack.push(x);
    }

    int dequeue() {
        if (outStack.empty()) {
            while (!inStack.empty()) {
                outStack.push(inStack.top());
                inStack.pop();
            }
        }

        if (outStack.empty()) {
            throw runtime_error("Queue is empty");
        }

        int front = outStack.top();
        outStack.pop();
        return front;
    }

    bool isEmpty() {
        return inStack.empty() && outStack.empty();
    }
};

int main() {
    QueueUsingStacks q;
    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    cout << q.dequeue() << endl;  // 10
    cout << q.dequeue() << endl;  // 20
    q.enqueue(40);
    cout << q.dequeue() << endl;  // 30
    cout << q.dequeue() << endl;  // 40

    return 0;
}

