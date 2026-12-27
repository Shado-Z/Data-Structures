#include <iostream>
using namespace std;
struct node{
        int val;
        node* next;
};

class stack
{
private:
    node* top;
    int size;
public:
    stack(const stack &)   = delete;
    stack& operator=(const stack &) = delete;
    stack(){
        top = nullptr;
        size = 0;
    }
    ~stack(){
        while(top){
            node* temp = top;
            top = top->next;
            delete temp;
        }
    }
    bool isEmpty(){
        return top == nullptr;
    }
    void pop(){
        if(!isEmpty()){
            node* temp = top;
            top = top->next;
            delete temp;
            size--;
        }
    }
    void push(int& val){
        node* newn = new node;
        newn->val = val;
        newn->next = top;
        top = newn;
        size++;
    }
    node* Top(){
        return top;
    }
    int Size(){
        return size;
    }
};

void print(node* top){
    node* temp = top;
    while(temp){
        cout << temp->val << " ";
        temp = temp->next;
    }
    cout << endl;
}
