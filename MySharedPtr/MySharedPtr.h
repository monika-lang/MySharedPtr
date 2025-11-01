#pragma once
#include "List.h"
template<typename T>
class MySharedPtr
{
	static SingleLinkedList<T*> list;
	static SingleLinkedList<int> ref_ammount;
	T* pointer;
public:
	MySharedPtr() { pointer = nullptr; list(); };
	MySharedPtr(T* point) {
		pointer = point;
		if (!list.find(pointer)) {
			list.push_back(pointer);
			ref_ammount.push_back(1);
		}
		else {
			int index;
			for (int i = 0; i < list.GetCount(); i++) {
				if (list[i] == pointer) {
					index = i;
					break;
				}
			}
			ref_ammount[index]++;
		}
	}

	MySharedPtr(const MySharedPtr& other) {
		pointer = other.pointer;
		int index;
		for (int i = 0; i < list.GetCount(); i++) {
			if (list[i] == pointer) {
				index = i;
				break;
			}
		}
		ref_ammount[index]++;
	}

	MySharedPtr(MySharedPtr&& other) {
		pointer = other.pointer;
	}

	T* get() {
		return pointer;
	}

	T operator*() {
		return *pointer;
	}

	T* operator->(){
		return pointer;
	}

	bool unique() {
		if (pointer != nullptr) {
			int index;
			for (int i = 0; i < list.GetCount(); i++) {
				if (list[i] == pointer) {
					index = i;
					break;
				}
			}
			if (ref_ammount[index] == 1) {
				return true;
			}
			return false;
		}
		return false;
	}

	int use_count() {
		int index;
		for (int i = 0; i < list.GetCount(); i++) {
			if (list[i] == pointer) {
				index = i;
				break;
			}
		}
		return ref_ammount[index];
	}

	void reset() {
		int index;
		for (int i = 0; i < list.GetCount(); i++) {
			if (list[i] == pointer) {
				index = i;
				break;
			}
		}

		if (--ref_ammount[index] == 0) {
			delete list[index];
			list.RemoveByIndex(index);
			ref_ammount.RemoveByIndex(index);
		}
		pointer = nullptr;
	}

	void reset(T* ptr) {
		reset();
		*this = MySharedPtr(ptr);
	}

	void swap(MySharedPtr& other) {
		T* temp_pointer = pointer;
		pointer = other.pointer;
		other.pointer = temp_pointer;
	}

	MySharedPtr& operator=(const MySharedPtr& other) {
		if (this == *other) return *this;
		int index;
		if (pointer != nullptr) {
			for (int i = 0; i < list.GetCount(); i++) {
				if (list[i] == pointer) {
					index = i;
					break;
				}
			}
			if (--ref_ammount[index] == 0) {
				list.RemoveByIndex(index);
				ref_ammount.RemoveByIndex(index);
			}
		}
		
		pointer = other.pointer;

		for (int i = 0; i < list.GetCount(); i++) {
			if (list[i] == pointer) {
				index = i;
				break;
			}
		}

		++ref_ammount[index];

		return *this;
	}

	MySharedPtr& operator=(MySharedPtr&& other) {
		int index;
		if (pointer != nullptr) {
			for (int i = 0; i < list.GetCount(); i++) {
				if (list[i] == pointer) {
					index = i;
					break;
				}
			}
			if (--ref_ammount[index] == 0) {
				list.RemoveByIndex(index);
				ref_ammount.RemoveByIndex(index);
			}
		}

		pointer = other.pointer;

		for (int i = 0; i < list.GetCount(); i++) {
			if (list[i] == pointer) {
				index = i;
				break;
			}
		}

		++ref_ammount[index];

		return *this;
	}
	~MySharedPtr() {
		reset();
	}





};

template<typename T>
SingleLinkedList<T*> MySharedPtr<T>::list;
template<typename T>
SingleLinkedList<int> MySharedPtr<T>::ref_ammount;

