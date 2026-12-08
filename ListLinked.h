#ifndef LIST_LINKED_H
#define LIST_LINKED_H

#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"

template <typename T>
class ListLinked : public List<T> {

    private:
 	Node<T>* first;
	int n;

    public:
	ListLinked();
	~ListLinked();
	T operator[](int pos) const;
	friend std::ostream& operator<<(std::ostream &out, ListLinked &list)  {
		out << "List => [";
        if (list.n > 0) {
            out << "\n";
            Node<T>* aux = list.first;
            while (aux != nullptr) {
                out << "  " << aux->data << "\n";
                aux = aux->next;
            }
        }
        out << "]";
        return out;
    }

    void insert(int pos, T e) override;
    void append(T e) override;
    void prepend(T e) override;
    T remove(int pos) override;
    T get(int pos) const override;
    int search(T e) const override;
    bool empty() const override;
    int size() const override;
};

template <typename T>
ListLinked<T>::ListLinked() : first(nullptr), n(0) {}

template <typename T>
ListLinked<T>::~ListLinked() {
    Node<T>* curr = first;
    while (curr != nullptr) {
        Node<T>* next_node = curr->next;
        delete curr;
        curr = next_node;
    }
    first = nullptr;
    n = 0;
}

template <typename T>
void ListLinked<T>::insert(int pos, T e) {
    if (pos < 0 || pos > n) {
        throw std::out_of_range("Posición inválida!");
    }
    if (pos == 0) {
        first = new Node<T>(e, first);
    } else {
        Node<T>* prev = first;
        for (int i = 0; i < pos - 1; ++i) {
            prev = prev->next;
        }
        prev->next = new Node<T>(e, prev->next);
    }
    ++n;
}

template <typename T>
void ListLinked<T>::append(T e) {
    insert(n, e);
}

template <typename T>
void ListLinked<T>::prepend(T e) {
    insert(0, e);
}

template <typename T>
T ListLinked<T>::remove(int pos) {
    if (pos < 0 || pos >= n) {
        throw std::out_of_range("Posición inválida!");
    }
    Node<T>* target = nullptr;
    T removed;
    if (pos == 0) {
        target = first;
        first = first->next;
    } else {
        Node<T>* prev = first;
        for (int i = 0; i < pos - 1; ++i) {
            prev = prev->next;
        }
        target = prev->next;
        prev->next = target->next;
    }
    removed = target->data;
    delete target;
    --n;
    return removed;
}

template <typename T>
T ListLinked<T>::get(int pos) const {
    if (pos < 0 || pos >= n) {
        throw std::out_of_range("Posición inválida!");
    }
    Node<T>* curr = first;
    for (int i = 0; i < pos; ++i) {
        curr = curr->next;
    }
    return curr->data;
}

template <typename T>
T ListLinked<T>::operator[](int pos) const {
    return get(pos);
}

template <typename T>
int ListLinked<T>::search(T e) const {
    Node<T>* curr = first;
    int idx = 0;
    while (curr != nullptr) {
        if (curr->data == e) {
            return idx;
        }
        curr = curr->next;
        ++idx;
    }
    return -1;
}

template <typename T>
bool ListLinked<T>::empty() const {
    return n == 0;
}

template <typename T>
int ListLinked<T>::size() const {
    return n;

};

#endif
