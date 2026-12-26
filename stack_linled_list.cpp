#include <iostream>
#define endl '\n' 
using namespace std;

template <typename type>
class stack
{
    public:
        stack(); // done
        ~stack(); // done 
        stack(const stack &)   = delete; // done
        stack& operator=(const stack &) = delete; // done

        void clear(); // done
        bool isEmpty() const; // done
        int size() const; // done

        void push(const type& element); // done
        bool pop(); // done
        type peek() const; // done
private:
    int m_Size;
    struct node{
        type val;
        node *next;
    };
    node *m_Top;

};

template <typename type>
stack<type>::stack(){
    m_Top = nullptr;
    m_Size = 0;
}

template <typename type>
void stack<type>::clear(){

    while(m_Top != nullptr){
        node *y = m_Top;
        m_Top = m_Top->next;
        delete y;
    }
    m_Size = 0;
}

template <typename type>
stack<type>::~stack(){
    clear();
}

template <typename type>
bool stack<type>::isEmpty() const{
    return m_Size == 0;
}

template <typename type>
int stack<type>::size() const{
    return m_Size;
}

template <typename type>
void stack<type>::push(const type& element){
    node *t = new node;
    t->val = element;
    t->next = m_Top;
    m_Top = t;
    m_Size++;
}

template <typename type>
bool stack<type>::pop(){
    if(isEmpty()) return 0;
    node *t = m_Top;
    m_Top = m_Top->next;
    delete t;
    m_Size--;
    return 1;
}

template <typename type>
type stack<type>::peek() const{
    return m_Top->val;
}


int main(){
    stack<int> st;
    //cout << st.size() << " " << st.peek() << endl;
    st.push(55);
    st.push(20);
    cout << st.size() << " " << st.peek() << endl;
    st.pop();
    cout << st.size() << " " << st.peek() << endl;

    return 0;
}
