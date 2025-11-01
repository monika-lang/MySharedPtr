#pragma once
#include <iostream>
using namespace std;

template <typename T>
struct Node {
	T data;
	Node* next;
	Node(T value, Node* _next) : data(value), next(_next) {};
};

template <typename T>
class SingleLinkedList
{
	Node<T>* head; // first element
	int count;
	void copyList(Node<T>* other_head) {
		RemoveAll();
		for (Node<T>* temp = other_head; temp != nullptr; temp = temp->next) {
			push_front(temp->data);
		}
	}
public:
	SingleLinkedList() :head(nullptr), count(0) {};
	~SingleLinkedList() { RemoveAll(); }

	void push_back(T value) {
		Node<T>* newNode = new Node<T>(value, nullptr);
		if (head == nullptr) {
			head = newNode;
			count++;
			return;
		}
		Node<T>* temp = head;
		while (temp->next != nullptr) {
			temp = temp->next;
		}

		temp->next = newNode;
		count++;
	};
	void push_front(T value) {
		Node<T>* newNode = new Node<T>(value, head);

		head = newNode;
		count++;
	};

	void RemoveByIndex(int index) {
		if (head == nullptr || index >= count) return;
		if (index == 0) {
			Node<T>* temp = head;
			head = temp->next;
			delete temp;
			count--;
			return;
		}
		Node<T>* temp = head;
		for (int i = 0; i < index; i++) {
			temp = temp->next;
		}
		Node<T>* toDelete = temp->next;
		temp->next = temp->next->next;
		count--;
		delete toDelete;
		return;
	}

	void Remove(T value) {
		if (head == nullptr) return;
		if (head->data == value) {
			Node<T>* temp = head;
			head = temp->next;
			delete temp;
			count--;
			return;
		}
		Node<T>* temp = head;

		while (temp->next != nullptr) {
			if (temp->next->data == value) {
				Node<T>* toDelete = temp->next;
				temp->next = temp->next->next;
				count--;
				delete toDelete;
				return;
			}
			temp = temp->next;
		}
	};
	void RemoveAll() {
		Node<T>* temp;
		while (head) {
			temp = head;
			head = head->next;
			delete temp;
			count--;
		}
	};
	void print() {
		if (count == 0) {
			cout << "List is empty.";
		}

		int temp_count = 0;
		cout << "Count: " << count << endl;
		for (Node<T>* temp = head; temp != nullptr; temp = temp->next) {
			cout << temp->data;
			(count - 1) == temp_count ? cout << " " : cout << " -> ";
			temp_count++;
		}
		cout << endl;
	};

	bool find(T value) {
		for (Node<T>* temp = head; temp != nullptr; temp = temp->next) {
			if (temp->data == value) {
				return true;
			}
		}
		return false;
	};

	SingleLinkedList<T>& operator=(const SingleLinkedList<T>& other) {
		if (this == &other) return *this;

		copyList(other.head);

		return *this;
	}

	T& operator[](int index) {
		int temp_count = 0;
		for (Node<T>* temp = head; temp != nullptr; temp = temp->next) {
			if (temp_count == index) {
				return temp->data;
			}
			temp_count++;
		}
	};

	int GetCount() {
		return count;
	}
};

