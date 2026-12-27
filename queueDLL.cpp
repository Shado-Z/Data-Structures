#include <iostream>
using namespace std;

struct node{
    string name;
    int age;
    node* next, *prev;
};
class queue
{
private:
    node* front;
    node* rare;
public:
    queue(){
        front = rare = nullptr;
    }
    ~queue(){
        while(front){
            node* temp = front;
            front = front->next;
            delete temp;
        }
    }
    void enQueue(string name, int age){
        node* newn = new node;
        newn->name = name;
        newn->age = age;
        newn->next = nullptr;
        newn->prev = rare;
        if(front == nullptr){
            front = rare = newn;
            return;
        }
        rare->next = newn;
        rare = newn;
    }
    void deQueue(){
        if(front != nullptr){
            if(front == rare){
                delete rare;
                front = rare = nullptr;
                return;
            }
            front = front->next;
            delete front->prev;
            front->prev = nullptr;
        }
    }
    node* Front(){
        return front;
    }
    void changeOldest(){
        if(front != nullptr || front->next != nullptr){
            node* temp = front, *maxn = front;
            while(temp){
                if(temp->age > maxn->age) maxn = temp;
                temp = temp->next;
            }
            if(maxn == front) return;
            maxn->prev->next = maxn->next;
            if(maxn == rare){
                rare = rare->prev;
            }
            else{
                maxn->next->prev = maxn->prev;
            }
            maxn->next = front;
            maxn->prev = nullptr;
            front->prev = maxn;
            front = maxn;
        }
    }
};