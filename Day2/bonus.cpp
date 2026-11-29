#include<iostream>

using namespace std;

// QueueUsingStacks with 2 stacks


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

    LinkedList& operator=(const LinkedList & l){
       
            while (!Isempty()) {
                popFromhead();
            }
            Node* curr = l.head;
            while (curr != nullptr) {
                insertAtTail(curr->data);
                curr = curr->next;
            }
        
        return *this;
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
    bool empty(){
        return (l.Isempty());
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

// QueueUsingStacks using 2 stacks ----------------------------------------------------------------------------------
// QueueUsingStacks using 2 stacks ----------------------------------------------------------------------------------
// QueueUsingStacks using 2 stacks ----------------------------------------------------------------------------------
class QueueUsingStacks{
    Stack St1, St2;

    public:
    QueueUsingStacks(){}
    void enqueue(int val){
        St1.push(val);
    }

    int dequeue(){
        if (St1.empty() && St2.empty()) {
            throw "Queue is empty";
        }
        if(St2.empty()){
            while(!St1.empty()){
                St2.push(St1.peak());
                St1.pop();
            }
        }
        return St2.pop();
    }

};




// ======================================================================================================================//
// ======================================================================================================================//
// ======================================================================================================================//
 
class llQueue{
    LinkedList L;

    public:
    llQueue(){}
    llQueue(const llQueue & q){

        L = q.L;
    }
    llQueue& operator=(const llQueue & q){
    
            L = q.L;
            return *this;
       
    }
    void enqueue(int val){
        L.insertAtTail(val);

    }
    bool empty(){
        return L.Isempty();
    }
    void dequeue(){
        if (empty()) throw "Queue is empty";
        L.popFromhead();
    }
    int size(){
        return L.GetCount();
    }
    int front(){
        if (empty()) throw "Queue is empty";
        return L[0];
    }
    // int back(){
    //     if (empty()) throw "Queue is empty";
    //     return L[L.GetCount() - 1];
    // }
    void clear(){
        while (!L.Isempty()) {
            L.popFromhead();
        }
    }
    
    ~llQueue(){
        clear();
    }
    

};


class StackUsingQueues{
    llQueue q1, q2;

    public:
    void push(int data){
        q2.enqueue(data);
       while(!q1.empty()){
                q2.enqueue(q1.front());
                q1.dequeue();

            }
           llQueue temp = q1;
           q1 = q2;
           q2 = temp;

     
    }


    int pop(){

        if(q1.empty()){
            throw "Queue is already empty ";
        }else{

        int p = q1.front();
        q1.dequeue();
        return p;
        }
    }



};

int main(){

    QueueUsingStacks q;
    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    cout << "Queue dequeued: " << q.dequeue() << endl; // 10
    cout << "Queue dequeued: " << q.dequeue() << endl; // 20

    q.enqueue(40);
    cout << "Queue dequeued: " << q.dequeue() << endl; // 30
    cout << "Queue dequeued: " << q.dequeue() << endl; // 40

    try {
        q.dequeue();
    } catch (const char* msg) {
        cout << "Queue empty check: " << msg << endl;
    }

    cout << "-------------------" << endl;



    StackUsingQueues s;
    s.push(1);
    s.push(2);
    s.push(3);

    cout << "Stack popped: " << s.pop() << endl; // 3
    cout << "Stack popped: " << s.pop() << endl; // 2

    s.push(4);
    cout << "Stack popped: " << s.pop() << endl; // 4
    cout << "Stack popped: " << s.pop() << endl; // 1

    try {
        s.pop();
    } catch (const char* msg) {
        cout << "Stack empty check: " << msg << endl;
    }


}
