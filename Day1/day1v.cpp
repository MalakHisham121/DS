#include <iostream>
#include <stdexcept>
#include<string>
using namespace std;


class Customer {
public:
    int id;
    string name;

    Customer(int id = 0, string name = "") : id(id), name(name) {}
};

template <typename T>
class MyVector {
    int capacity;
    int count ;
    T* arr;
    void adjustCap(){
        capacity*=2;
        T * newArr = new T [capacity];
        for(int i =0;i<count;i++){
            newArr[i] = arr[i];
        }
        delete[]arr;
        arr = newArr;
    }
    public:
    MyVector(){
        capacity = 2;
        count  =0;
        arr = new T[capacity];

    }
    ~MyVector(){
        delete[]arr;
    }

    int size() const {
        return count;
    }

    int getCapacity() const {
        return capacity;
    }

    T& operator[](int idx) {
        if (idx < 0 || idx >= count) {
            throw out_of_range("Index out of bounds");
        }
        return arr[idx];
    }
    void push_back(T val) {
        if (count == capacity) {
            adjustCap();
        }
        arr[count++] = val;
    }

    void pop_back() {
        if (count > 0) {
            count--;
        }
    }

    void clear() {
        count = 0;
    }


};
int main(){

    MyVector<int> v1;
    v1.push_back(10);
    v1.push_back(20);
    v1.push_back(30);
    v1[1] = 25;
    v1.pop_back();
    v1.clear();

    MyVector<double> v2;
    v2.push_back(3.14);
    v2.push_back(2.71);
    v2.push_back(1.41);
   // cout << "v2[2]: " << v2[2] << ", cap: " << v2.getCapacity() << endl;

    MyVector<Customer> cus;
    cus.push_back(Customer(1, "Sara"));
    cus.push_back(Customer(2, "Omar"));
    cus.push_back(Customer(3, "Lina"));
    cus[0].name = "Sara Ali";

}