#include<iostream>
#include<string>
#include<stdexcept>


using namespace std;

template <typename T>
class HashNode{
    public:
    string key;
    T val;
    HashNode * next;

HashNode(const string& k, const T& v) : key(k), val(v), next(nullptr) {}
};

template<typename T>

class HashTable{
    HashNode<T> ** buckets;
    int cap;
    int currsz;
    int hashFn(const string & k) {
        unsigned long hash = 0;
        for(char c: k){
            hash = (hash*31)+c;
        }
        return hash % cap;
    }

    public:
        HashTable(int cap =10): cap(cap), currsz(0){
            buckets = new HashNode<T>*[cap];
        for (int i = 0; i < cap; ++i) {
            buckets[i] = nullptr;
        }
        }

      ~HashTable() {
        for (int i = 0; i < cap; ++i) {
            HashNode<T>* curr = buckets[i];
            while (curr != nullptr) {
                HashNode<T>* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
        delete[] buckets;
    }

    void insert(const string& k, const T& val) {
        int idx = hashFn(k);
        HashNode<T>* curr = buckets[idx];

        while (curr != nullptr) {
            if (curr->key == k) {
                curr->val = val;
                return;
            }
            curr = curr->next;
        }

        HashNode<T>* newNode = new HashNode<T>(k, val);
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
    }

    T get(const string& k) {
        int idx = hashFn(k);
        HashNode<T>* curr = buckets[idx];

        while (curr != nullptr) {
            if (curr->key == k) {
                return curr->val;
            }
            curr = curr->next;
        }

        throw out_of_range("Key not found");
    }

    bool remove(const string& k) {
        int index = hashFn(k);
        HashNode<T>* curr = buckets[index];
        HashNode<T>* prev = nullptr;

        while (curr != nullptr) {
            if (curr->key == k) {
                if (prev == nullptr) {
                    buckets[index] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }

        return false;
    }

};

template <typename T>
class Dictionary {
private:
    HashTable<T> table;

public:
    Dictionary(int cap = 10) : table(cap) {}

    void insert(const string& key, const T& value) {
        table.insert(key, value);
    }

    T get(const string& key) {
        return table.get(key);
    }

    bool remove(const string& key) {
        return table.remove(key);
    }
};




int main(){
    // These are names of my brother and sisters , I love    them alot :)
    Dictionary<int> scores(5);
    scores.insert("Safa", 95);
    scores.insert("Doha", 88);

    cout << "Safa: " << scores.get("Safa") << endl;

    scores.insert("Ahmed", 92);
    cout << "Updated Ahmed : " << scores.get("Ahmed") << endl;

    scores.remove("Safa");

}