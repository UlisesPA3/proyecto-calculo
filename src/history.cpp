#include <iostream>
#include <string>

// Node structure for doubly linked list
struct OperationNode {
    std::string operation;
    std::string result;
    std::string timestamp;
    OperationNode* prev;
    OperationNode* next;

    OperationNode(std::string op, std::string res, std::string ts) 
        : operation(op), result(res), timestamp(ts), prev(nullptr), next(nullptr) {}
};

class OperationHistory {
private:
    OperationNode* head;
    OperationNode* tail;

public:
    OperationHistory() : head(nullptr), tail(nullptr) {}

    void addOperation(std::string op, std::string res, std::string ts) {
        OperationNode* newNode = new OperationNode(op, res, ts);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    void displayHistory() {
        OperationNode* current = head;
        std::cout << "--- Operation History ---" << std::endl;
        while (current) {
            std::cout << "[" << current->timestamp << "] " 
                      << current->operation << " = " << current->result << std::endl;
            current = current->next;
        }
        std::cout << "-------------------------" << std::endl;
    }

    ~OperationHistory() {
        OperationNode* current = head;
        while (current) {
            OperationNode* target = current;
            current = current->next;
            delete target;
        }
    }
};

int main() {
    OperationHistory history;
    history.addOperation("Area: x^2 and x from 0 to 1", "0.166666", "2026-02-28T23:25:00Z");
    history.addOperation("Partial Fractions: 1 / ((x-1)(x+1))", "0.5*ln|x-1| - 0.5*ln|x+1|", "2026-02-28T23:26:00Z");
    history.displayHistory();
    return 0;
}
