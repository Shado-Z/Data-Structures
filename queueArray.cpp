#include <iostream>
using namespace std;

class queue
{
public:
    queue(int size){
        front = rare = -1;
        max_size = size;
        arr = new int[size];
    }
    ~queue(){
        delete[] arr;
    }
    bool isFull(){
        return (front == 0 && rare == max_size - 1) || (front - rare == 1);
    }
    bool isEmpty(){
        return front == -1;
    }
    void enQueue(int a){
        if(!isFull()){
            if(rare == max_size - 1) rare = 0;
            else rare++;
            if(front == -1) front = rare;
            arr[rare] = a;
        }
    }
    void deQueue(){
        if(!isEmpty()){
            if(front == rare){
                front = rare = -1;
                return;
            }
            if(front == max_size - 1) front = 0;
            else front++;
        }
    }
    int peek(){
        if(!isEmpty()) return arr[front];
        return -1;
    }

private:
    int front;
    int rare;
    int max_size;
    int* arr;
};