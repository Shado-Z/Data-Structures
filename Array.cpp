#include <iostream>
using namespace std;
template <typename type>
class Array{
public:
	Array();
    Array(int s);
    Array(const Array & ar);
    ~Array();
    Array& operator=(const Array & ar);
    bool operator==(const Array & ar);
    void read();
    void write() const;
    int getSize() const;
    void copyFrom(const Array &sec);
    bool setValue(int i,const type &a);
    bool isEqual(const Array &sec) const;
private:
    int m_size;
    type* m_data;
};

template <typename type>
Array<type>::Array(){
	m_size = 0;
	m_data = new type[0];
}

template <typename type>
Array<type>::Array(const Array & ar){
	delete[] m_data;
	m_size=  ar.m_size;
	m_data = new type[m_size];
	for(int i = 0; i < m_size; i++)m_data[i] = ar.m_data[i];
}

template <typename type>
bool Array<type>::setValue(int i,const type &a){
	if(i >= m_size || i < 0) return 0;
	m_data[i] = a;
	return 1;
}

template <typename type>
Array<type>& Array<type>::operator=(const Array & ar){
	if(this == &ar) return *this;
	delete[] m_data;
	m_size = ar.m_size;
	m_data = new type[m_size];
	for(int i = 0; i < m_size; i++) m_data[i] = ar.m_data[i];
	return *this;
}

template <typename type>
bool Array<type>::operator==(const Array & ar){
	if(isEqual(ar)) return 1;
	return 0;
}

template <typename type>
Array<type>::Array(int s){
	m_size = s;
	m_data = new type[s];
}
template <typename type>
Array<type>::~Array(){
	delete[] m_data;
}


template <typename type>
void Array<type>::read(){
	delete[] m_data;
	cin >> m_size;
	m_data = new type[m_size];
	for(int i = 0; i < m_size; i++) cin >> m_data[i];
}

template <typename type>
void Array<type>::write() const{
	for(int i = 0; i < m_size; i++) cout << m_data[i] << " ";
	cout << endl;
}

template <typename type>
int Array<type>::getSize() const{
	return m_size;
}

template <typename type>
void Array<type>::copyFrom(const Array &sec){
	delete[] m_data;
	m_size = sec.m_size;
	m_data = new type[m_size];
	for(int i = 0; i < m_size; i++) m_data[i] = sec.m_data[i];
}

template <typename type>
bool Array<type>::isEqual(const Array &sec) const{
	if(m_size != sec.m_size) return 0;
	for(int i = 0; i < m_size; i++){
		if(m_data[i] != sec.m_data[i]) return 0;
	}
	return 1;
}
