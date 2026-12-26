#include <iostream>
using namespace std;

struct node{
	int val;
	node* next;
	node* prev;
};

class dll{
public:
	dll(){
		head = tail = nullptr;
	}
	~dll(){
		while(head != nullptr){
            node*  t = head;
            head = head->next;
            delete t;
        }
	}
	bool isEmpty(){
		return head == nullptr;
	}
	void InsertAtB(int v){
	    node* t = new node;
        t->val = v;
        t->next = head;
        t->prev = nullptr;
        if(head == nullptr){
            head = tail = t;
            return;
        }
        head->prev = t;
        head = t;
	}
	void InsertAtE(int v){
		node* t = new node;
        t->val = v;
        t->prev = tail;
        t->next = nullptr;
        if(head == nullptr){
            head = tail = t;
            return;
        }
        tail->next = t;
        tail = t;
	}
	node* search(int m){
		node* temp = head;
        while(temp != nullptr){
            if(temp->val == m) return temp;
            temp = temp->next;
        }
        return nullptr;
	}
	void insertA(int a, int v){
        node* t = search(a);
        if(t){
            if(t == tail){
                    InsertAtE(v);
                    return;
            }
            node* k = new node;
            k->val = v;
            k->next = t->next;
            k->prev = t;
            t->next->prev = k;
            t->next = k;
        }
	}
	void insertB(int a, int v){
		node* t = search(a);
        if(t){
            if(t == head){
                InsertAtB(v);
                return;
            }
            node* k = new node;
            k->val = v;
            k->next = t;
            k->prev = t->prev;
            t->prev->next = k;
            t->prev = k;
        }
	}
	void deFB(){
		if(!isEmpty()){
            if(head == tail){
                delete head;
                head = tail = nullptr;
                return;
            }
            node* t = head;
            head = head->next;
            if(head) head->prev = nullptr;
            delete t;
        }
	}
	void deFE(){
		if(!isEmpty()){
            if(head == tail){
                delete head;
                head = tail = nullptr;
                return;
            }
            node* t = tail;
            tail = tail->prev;
            if(tail) tail->next = nullptr;
            delete t;
        }
	}
	void DeS(int m){
		node* t = search(m);
        if(t){
            if(t == head){
                deFB();
                return;
            }
            if(t == tail){
                deFE();
                return;
            }
            t->prev->next = t->next;
            t->next->prev = t->prev;
            delete t;
        }
	}
    void deleteV(){
        if(!isEmpty()){
            int v = head->val;
            node* temp = head->next;
            while(temp){
                if(temp->val == v){
                    if(temp == tail){
                        tail->prev->next = nullptr;
                        tail = tail->prev;
                        delete temp;
                        return;
                    }
                    node* t = temp;
                    temp = temp->next;
                    temp->prev = temp->prev->prev;
                    t->prev->next = temp;
                    delete t;
                }
                else temp = temp->next;
            }
        }
    }
    void InsertIntoSorted(int v){
        node* t = new node;
        t->val = v;
        if(!head){
            t->next = nullptr;
            t->prev = nullptr;
            head = tail = t;
            return;
        }
        node* temp = head;
        while(temp && temp->val < v) temp = temp->next;
        if(temp == head){
            t->next = head;
            t->prev = nullptr;
            head->prev = t;
            head = t;
            return;
        }
        if(temp == nullptr){
            t->next = nullptr;
            t->prev = tail;
            tail->next = t;
            tail = t;
            return;
        }
        t->next = temp;
        t->prev = temp->prev;
        temp->prev->next = t;
        temp->prev = t;
    }
    void InsertAfter0(){
        node* temp = head;
        while(temp){
            if(temp->val == 0){
                node* t = new node;
                t->val = -1;
                if(temp == tail){
                    t->next = nullptr;
                    t->prev = tail;
                    tail->next = t;
                    tail = t;
                    return;
                }
                t->next = temp->next;
                t->prev = temp;
                temp->next->prev = t;
                temp->next = t;
            }
            temp = temp->next;
        }
    }
	void print(){
		node* temp = head;
        while(temp){
            cout << temp->val << " ";
            temp = temp->next;
        }
        cout << endl;
	}
	node* getH(){
		return head;
	}
    node* getT(){
		return tail;
	}
private:
	node* head;
	node* tail;
};
