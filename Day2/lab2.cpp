#include <iostream>


using namespace std;

// command to run 
//  g++ -std=c++17 lab2.cpp -o lab2 ; ./lab2

class Node {
public:
    int data;
    Node* next;

    Node(int d) {
        data = d;
        next = nullptr;
    }
};

class LinkedList {

private:
    Node* head;
    Node* tail;

public:
    LinkedList() {
        head = nullptr;
        tail = nullptr;
    }
    LinkedList(const LinkedList & l){
        head = nullptr;
        tail = nullptr;
        Node* curr = l.head;
        while (curr != nullptr) {
            insertAtTail(curr->data);
            curr = curr->next;
        }
    }

    bool Isempty(){
        return (head==nullptr);
    }
    void insertAtHead(int d) {
        Node* newNode = new Node(d);
        if (head == nullptr) {
            head = tail = newNode;
            return;
        }
        newNode->next = head;
        head = newNode;
    }

    void insertAtTail(int d) {
        Node* newNode = new Node(d);
        if (tail == nullptr) {
            head = tail = newNode;
            return;
        }
        tail->next = newNode;
        tail = newNode;
    }

    void deleteValue(int d) {
        if (head == nullptr) return;

        if (head->data == d) {
            Node* temp = head;
            head = head->next;
            if (head == nullptr) tail = nullptr;
            delete temp;
            return;
        }

        Node* curr = head;
        while (curr->next != nullptr && curr->next->data != d) {
            curr = curr->next;
        }

        if (curr->next != nullptr) {
            Node* temp = curr->next;
            curr->next = curr->next->next;
            if (temp == tail) tail = curr;
            delete temp;
        }
    }

    bool search(int d) {
        Node* curr = head;
        while (curr != nullptr) {
            if (curr->data == d) return true;
            curr = curr->next;
        }
        return false;
    }

    void display() {
        Node* curr = head;
        while (curr != nullptr) {
            cout << curr->data << " -> ";
            curr = curr->next;
        }
        cout << "NULL" << endl;
    }


    void InsertAfter(int data , int afterData){
        Node* curr = head;
        while (curr != nullptr) {
            if(curr->data == data){
                Node* newNode = new Node(afterData);
                Node* temp = curr->next;
                curr->next = newNode;
                newNode -> next = temp;
                if (curr == tail) {
                    tail = newNode;
                }
                break;
            }
            curr = curr->next;
        }

    }

    void InsertBefore(int data, int beforeData){
       if (head == nullptr) return;

        if (head->data == data) {
            Node* newNode = new Node(beforeData);
            newNode->next = head;
            head = newNode;
            return;
        }

        Node* curr = head;
        while (curr->next != nullptr) {
            if (curr->next->data == data) {
                Node* newNode = new Node(beforeData);
                newNode->next = curr->next;
                curr->next = newNode;
                break;
            }
            curr = curr->next;
        }


    }

    int GetCount(){
        int counter =0;
        Node* curr = head;
        while (curr != nullptr) {
            counter++;
            curr = curr->next;
        }
        return counter;

    }
    int GetDataByIndex(int index){
        if (index < 0) return -1;

        Node* curr = head;
        int currentIndex = 0;

        while (curr != nullptr) {
            if (currentIndex == index) {
                return curr->data;
            }
            curr = curr->next;
            currentIndex++;
        }

        return -1;
    }

   void popFromhead(){
    if (head == nullptr) return;

    
        Node* temp = head;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete temp;
        return;
        

   }

    int& operator[](int idx){
        Node* curr = head;
        int currentIndex = 0;

        while (curr != nullptr) {
            if (currentIndex == idx) {
                return curr->data;
            }
            curr = curr->next;
            currentIndex++;
        }
        throw out_of_range("Index out of bounds");
    }



    ~LinkedList() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
    }


};


class Stack{

    LinkedList  l;

    public:
    Stack(){};
    Stack(const Stack & St){
        l = St.l;
    }
   
    int peak(){
        return l[0];
    }

    void push(int data){
        l.insertAtHead(data);
    }

    int pop(){
       if (l.Isempty()) throw "Stack is already empty";
        int val = l.GetDataByIndex(0);
        l.popFromhead();
        return val;
    }
    void clear (){
        while(!l.Isempty())l.popFromhead();
    }
   
    ~Stack(){
        clear();
    }

};






int Factorial(int n){
  Stack* st = new Stack();
  if(n<0) throw "N is negative number";
  int count =0;
  
  st->push(1);
  while(n>=2){
    st->push(n);
    n--;
    count++;
  }
  // 1 4 6
  while(count>1){
    int peak = st->peak();
    st->pop();
    int p2 = st->peak();
    st->pop();
    st->push(p2 * peak);
    
    count--;
  }


  int result = st->peak();
  delete st;
  return result;


}
int main(){

    cout<<Factorial(5)<<endl;
 

}


int Factorial(int n){
  Stack* st = new Stack();
  if(n<0) throw "N is negative number";
  int count =0;
  
  st->push(1);
  while(n>=2){
    st->push(n);
    n--;
    count++;
  }
  // 1 4 6
  while(count>1){
    int peak = st->peak();
    st->pop();
    int p2 = st->peak();
    st->pop();
    st->push(p2 * peak);
    
    count--;
  }


  int result = st->peak();
  delete st;
  return result;


}
int main(){

    cout<<Factorial(5)<<endl;
 

}