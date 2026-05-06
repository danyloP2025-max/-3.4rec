#include <iostream>

// Структура вузла кільцевого односпрямованого списку
struct Node {
    int data;
    Node* next;
};

// Рекурсивна функція для видалення елементів перед цільовим значенням
// current - вузол, який ми перевіряємо як "попередника попередника"
// stopNode - точка зупинки рекурсії (початкова голова), щоб не ходити по колу вічно
void removeRecursive(Node*& tail, Node* current, Node* stopNode, int targetValue, bool& changed) {
    if (current == nullptr || (current->next == stopNode && !changed)) {
        return; // Базовий випадок: список порожній або коло завершено
    }

    Node* toDelete = current->next;
    Node* targetCandidate = toDelete->next;

    if (targetCandidate->data == targetValue) {
        // Видалення вузла toDelete
        current->next = targetCandidate;

        if (toDelete == tail) {
            tail = current; // Оновлюємо хвіст, якщо видалили його
        }

        delete toDelete;
        changed = true;

        // Після видалення пробуємо знову з цієї ж позиції (рекурсивний виклик)
        removeRecursive(tail, current, stopNode, targetValue, changed);
    }
    else {
        // Якщо не видалили, переходимо до наступного вузла (рекурсивний виклик)
        // Якщо ми дійшли до кінця кола, зупиняємось
        if (toDelete != stopNode) {
            removeRecursive(tail, toDelete, stopNode, targetValue, changed);
        }
    }
}

// Функція-обгортка для запуску рекурсії
void startRecursiveRemoval(Node*& tail, int targetValue) {
    if (tail == nullptr || tail->next == tail) return;

    bool changed = false;
    // Починаємо з хвоста, щоб перевіряти перший елемент (tail->next)
    removeRecursive(tail, tail, tail->next, targetValue, changed);

    // Якщо відбулися зміни, варто пройти ще раз, щоб обробити нові сусідні елементи
    if (changed) {
        startRecursiveRemoval(tail, targetValue);
    }
}

// Ітеративне додавання (для зручності формування списку)
void addToEnd(Node*& tail, int value) {
    Node* newNode = new Node{ value, nullptr };
    if (tail == nullptr) {
        newNode->next = newNode;
        tail = newNode;
    }
    else {
        newNode->next = tail->next;
        tail->next = newNode;
        tail = newNode;
    }
}

// Рекурсивне виведення списку
void printRecursive(Node* current, Node* stopNode) {
    std::cout << current->data << " -> ";
    if (current->next != stopNode) {
        printRecursive(current->next, stopNode);
    }
    else {
        std::cout << "(back to start)" << std::endl;
    }
}

void displayList(Node* tail) {
    if (tail == nullptr) {
        std::cout << "List is empty." << std::endl;
        return;
    }
    printRecursive(tail->next, tail->next);
}

// Рекурсивне видалення всього списку для очищення пам'яті
void clearMemoryRecursive(Node* current, Node* tail) {
    if (current == tail) {
        delete current;
        return;
    }
    Node* nextNode = current->next;
    delete current;
    clearMemoryRecursive(nextNode, tail);
}

void deleteList(Node*& tail) {
    if (tail == nullptr) return;
    clearMemoryRecursive(tail->next, tail);
    tail = nullptr;
}

int main() {
    Node* myList = nullptr;
    int n, val, target;

    std::cout << "Enter number of elements: ";
    std::cin >> n;
    for (int i = 0; i < n; i++) {
        std::cin >> val;
        addToEnd(myList, val);
    }

    std::cout << "Current list:\n";
    displayList(myList);

    std::cout << "Enter target value: ";
    std::cin >> target;

    startRecursiveRemoval(myList, target);

    std::cout << "After removal:\n";
    displayList(myList);

    deleteList(myList);
    return 0;
}