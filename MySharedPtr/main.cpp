#include <iostream>
#include "MySharedPtr.h"

using namespace std;
template<typename T>
MySharedPtr<T> make_MyShared(T var) {
	return MySharedPtr<T>(new T(var));
}

struct Sample {
	int data;
	Sample(int d) : data(d) {};
};

int main() {


	MySharedPtr<Sample> ptr_int = make_MyShared(Sample(42));

	ptr_int.unique() ? cout << "Unique" << endl : cout << "Not special" << endl;

	MySharedPtr<Sample> ptr_int2 = ptr_int;

	ptr_int.unique() ? cout << "Unique" << endl : cout << "Not special" << endl;

	MySharedPtr<Sample> pointer_int(new Sample(46));

	cout << "Ptr_int adress: " << ptr_int.get() << endl;
	cout << "Ptr_int2 adress: " << ptr_int2.get() << endl;

	cout << pointer_int->data << " " << (*pointer_int).data << endl;

	pointer_int.swap(ptr_int);

	cout << "Ptr_int adress: " << ptr_int.get() << endl;
	cout << "Ptr_int2 adress: " << ptr_int2.get() << endl;

	cout << pointer_int->data << " " << (*pointer_int).data << endl;

	Sample got = *ptr_int;

	cout << "Transferred data from swapped ptr_int: " << got.data << endl;

	cout << pointer_int.use_count() << endl;

	ptr_int2.reset(new Sample(69));

	cout << pointer_int.use_count() << endl;

	cout << ptr_int2->data << endl;

}

