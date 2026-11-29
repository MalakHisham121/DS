#include <iostream>

using namespace std;

class CircularQueue{
    int * arr;
    int head , tail;
    
    public:
    CircularQueue(){
        arr = new int[5];
        head = tail =-1;
    }
    void enqueue(int val){
        if(!full()){

        if(head==-1) head =0;
        tail++;
        tail%= 5;
        arr[tail] = val;
        }
        else 
        throw "Queue is full";

        
    }
    void dequeue(){
        if (empty()) throw "Queue is empty ";
        
    if(tail==head) {
        head = tail =-1;
    }
    else
    head++, head %= 5;
                
    }
    int front(){
        if (empty()) throw "Queue is empty ";
        return arr[head];
    }
    int back(){
        if (empty()) throw "Queue is empty ";
        return arr[tail];
    }
    bool empty(){
        return(head==-1 );

    }
    bool full(){
        if(empty()) return 0;
        if((head - ((tail+1)%5))==0 )return 1;
        return 0;
    }
    int size(){
        if(head ==-1) return 0;
        if(tail<head)
            return (tail + (5-head) + 1);
        return ((tail -head) +1);
    }
    ~CircularQueue(){
        delete []arr;
    }



};


int main(){
    CircularQueue q;
    cout << "Empty: " << q.empty() << ", Size: " << q.size() << endl;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    cout << "Front: " << q.front() << ", Back: " << q.back() << ", Size: " << q.size() << endl;

    q.dequeue();
    q.dequeue();
    cout << "After 2 dequeues -> Front: " << q.front() << ", Back: " << q.back() << ", Size: " << q.size() << endl;

    q.enqueue(40);
    q.enqueue(50);
    q.enqueue(60);
    q.enqueue(70);
    cout << "Full: " << q.full() << ", Size: " << q.size() << endl;
    cout << "Front: " << q.front() << ", Back: " << q.back() << endl;

    while(!q.empty()){
        cout << q.front() << " ";
        q.dequeue();
    }
cout << endl << "Empty after drain: " << q.empty() << ", Size: " << q.size() << endl;
}
