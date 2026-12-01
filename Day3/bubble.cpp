#include <iostream>

using namespace std;

// command to run the code 
// g++ -std=c++17 bubble.cpp -o bubble ; ./bubble 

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


// topic , presentation time ,


void BubbleSort(LinkedList & l){
    int size = l.GetCount();
    bool sw =1;
    for(int i =0;i<size-1 && sw;i++){
        sw =0;
        for(int j = 0;j<size -1-i;j++){
            if(l[j] > l[j+1])
                swap(l[j], l[j+1]), sw = 1;
        }
    }

}

void SelectionSort(LinkedList & l){
    int size = l.GetCount();

    for(int i =0;i<size-1 ;i++){
        int miIdx = i;
        for(int j = i+1;j<size;j++){
            if(l[j]<l[miIdx]) miIdx =j;

        }
        if(i!=miIdx)
            swap(l[miIdx], l[i]);
    }
}

// return index
int BinarySearch(LinkedList & l, int target){


    int left =0, r= l.GetCount()-1 , mid = left+ (r-left)/2;

    while(left<=r){
        mid = left+ (r-left)/2;
        if(l[mid]==target) return mid;
        if(l[mid]<target) left = mid+1;
        else r = mid-1;
    }

    return -1;

}



int main() {
    LinkedList original;
    int values[] = {42, 15, 8, 23, 4, 16};
    for (int v : values) {
        original.insertAtTail(v);
    }

    cout << "Original list: ";
    original.display();

    LinkedList bubbleList(original);
    BubbleSort(bubbleList);
    cout << "After BubbleSort: ";
    bubbleList.display();

    LinkedList selectionList(original);
    SelectionSort(selectionList);
    cout << "After SelectionSort: ";
    selectionList.display();

    int targetPresent = 23;
    int idxFound = BinarySearch(bubbleList, targetPresent);
    if (idxFound != -1) {
        cout << "Found " << targetPresent << " at index " << idxFound << endl;
    } else {
        cout << targetPresent << " not found in list" << endl;
    }

    int targetMissing = 99;
    int idxMissing = BinarySearch(bubbleList, targetMissing);
    cout << "Searching for " << targetMissing << " returned index: " << idxMissing << endl;

    LinkedList emptyList;
    BubbleSort(emptyList);
    SelectionSort(emptyList);
    cout << "Empty list search result: " << BinarySearch(emptyList, 10) << endl;

    return 0;
}