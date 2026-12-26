#include <iostream>
#define endl '\n' 
using namespace std;

template <typename type>
class stack
{
    public:
        stack(int capacity); // done
        ~stack(); // done
        stack(const stack &)   = delete;
        &operator=(const stack &) = delete;

        void clear(); // done
        bool isEmpty() const; // done
        bool isFull() const; // done
        int size() const; // done

        bool push(const type& element); // done
        bool pop(type &element); // done
        bool peek(type &element) const; // done
private:
int m_MaxSize;
int m_Top;
type *m_Data;
};

template <typename type>
stack<type>::stack(int capacity){
    m_Data = new type[capacity];
    m_Top = -1;
    m_MaxSize = capacity;
}

template <typename type>
stack<type>::~stack(){
    delete[] m_Data;
}

template <typename type>
void stack<type>::clear(){
    m_Top = -1;
}

template <typename type>
bool stack<type>::isEmpty() const{
    return m_Top == -1;
}

template <typename type>
bool stack<type>::isFull() const{
    return m_Top == m_MaxSize - 1;
}

template <typename type>
int stack<type>::size() const{
    return m_MaxSize - m_Top + 1;
}

template <typename type>
bool stack<type>::push(const type& element){
    if(isFull()) return 0;
    m_Data[m_Top + 1] = element;
    m_Top++;
    return 1;
}

template <typename type>
bool stack<type>::pop(type &element){
    if(isEmpty()) return 0;
    element = m_Data[m_Top];
    m_Top--;
    return 1;
}

template <typename type>
bool stack<type>::peek(type &element) const{
    if(isEmpty()) return 0;
    element = m_Data[m_Top];
    return 1;
}

int main(){
    stack<int> st(1);
    st.push(5);
    stack<int> st2(6);

    return 0;
}
