#include <iostream>
using namespace std;

class stack
{
private:
    int max_size;
    int* arr;
    int top;
public:
    stack(const stack &)   = delete;
    stack& operator=(const stack &) = delete;
    stack(int size){
        top = -1;
        max_size = size;
        arr = new int[size];
    }
    ~stack(){
        delete[] arr;
    }
    bool isEmpty(){
        return top == -1;
    }
    bool isFull(){
        return top == max_size - 1;
    }
    void pop(){
        if(!isEmpty()){
            top--;
        }
    }
    void push(int& val){
        if(!isFull()){
            top++;
            arr[top] = val;
        }
    }
    int* getA(){
        return arr;
    }
    int Top(){
        return top;
    }
};

void print(int top, int* arr){
    for(int i = 0; i <= top; i++) cout << arr[i] << " ";
    cout << endl;
}
