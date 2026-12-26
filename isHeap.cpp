#include <iostream>
#include <random>
#include <vector>
using namespace std;

random_device rd;
mt19937 gen(rd());
uniform_int_distribution<int> valueDist(1, 1000000);
uniform_int_distribution<int> operationDist(0, 1);


template <typename ElementType>
class Heap
{
public:
    Heap(int maxSize);
    ~Heap();
    void clear();
    bool isEmpty() const;
    bool isFull() const;
    void print() const;
    bool insert(const ElementType& val);  
    bool peekMax(ElementType& value) const;
    bool extractMax(ElementType& maxVal);
    bool isHeap() const;
private:
    int m_MaxSize;     
    vector<ElementType> m_Data;
};

template <typename ElementType>
Heap<ElementType>::Heap(int maxSize)
{
    m_MaxSize = maxSize;
    m_Data.push_back(ElementType());
}

template <typename ElementType>
Heap<ElementType>::~Heap(){}

template <typename ElementType>
void Heap<ElementType>::clear()
{
    m_Data.resize(1);
}

template <typename ElementType>
bool Heap<ElementType>::isEmpty() const
{
    return m_Data.size() == 1;
}

template <typename ElementType>
bool Heap<ElementType>::isFull() const
{
    return (int)m_Data.size() -1 == m_MaxSize;
}

template <typename ElementType>
void Heap<ElementType>::print() const
{
    cout << "Heap: ";
    if (!isEmpty())
    {
        for (int i = 1; i < (int)m_Data.size(); ++i)
            cout << m_Data[i] << " ";
    }
    cout << std::endl;
}

template <typename ElementType>
bool Heap<ElementType>::peekMax(ElementType& value) const
{
    if (!isEmpty())
    {
        value = m_Data[1];
        return true;
    }
    return false;
}

template <typename ElementType>
bool Heap<ElementType>::insert(const ElementType& val)
{
    if (!isFull())
    {
        m_Data.push_back(val);
        int current = (int)m_Data.size() - 1;
        while (current > 1)
        {
            int parent = current / 2;
            if (m_Data[parent] < m_Data[current])
            {
                swap(m_Data[parent], m_Data[current]);
                current = parent;
            }
            else
            {
                break;
            }
        }
        return true;
    }
    return false;
}

template <typename ElementType>
bool Heap<ElementType>::extractMax(ElementType& maxVal)
{
    if (!isEmpty())
    {
        maxVal = m_Data[1];
        m_Data[1] = m_Data.back();
        m_Data.pop_back();
        int last_element = (int)m_Data.size() - 1;
        int current = 1;
        bool ready_fixed = false;
        while (!ready_fixed)
        {
            int left = current*2;
            int right = current*2 + 1;
            int largest = current;
            if (left <= last_element && m_Data[largest] < m_Data[left])
                largest = left;
            if (right <= last_element && m_Data[largest] < m_Data[right])
                largest = right;
            if (largest != current)
            {
                swap(m_Data[largest], m_Data[current]);
                current = largest;
            }
            else
                ready_fixed = true;
        }
        return true;
    }
    return false;
}

template <typename ElementType> // the is heap fun
bool Heap<ElementType>::isHeap() const
{
    if(!isEmpty()){
        for(int i = m_Data.size() - 1; i > 1; i--){
            if(m_Data[i] > m_Data[i / 2]) return 0;
        }
        return 1;
    }
    else return 1;
}

int main(){
    Heap<int> h1(10020);
    
    for(int i = 0; i < 10000; i++){
        int x = valueDist(gen);
        h1.insert(x);
    }
    cout << "After inserting 10000 random values: ";
    if(h1.isHeap()) cout << "Heap\n";
    else cout << "Not Heap\n";

    for(int i = 1; i <= 20; i++){
        if(operationDist(gen)){
            int x;
            h1.extractMax(x);
            if(h1.isHeap()) cout << i << ": extract " << x << "  ->  Heap\n";
            else cout << i << ": extract " << x << "  ->  Not Heap\n";
        }
        else {
            int x = valueDist(gen);
            h1.insert(x);
            if(h1.isHeap()) cout << i << ": insert " << x << "  ->  Heap\n";
            else cout << i << ": insert " << x << "  ->  Not Heap\n";
        }
    }
}

