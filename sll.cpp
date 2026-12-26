#include <iostream>
using namespace std;

struct node{
	int val;
	node* next;
};

class sll{
public:
	sll(){
		head = nullptr;
	}
	~sll(){
		while(head){
			node* t = head;
			head = head->next;
			delete t;
		}
	}
	bool isEmpty(){
		return head == nullptr;
	}
	void InsetAtB(int v){
	    node* t = new node;
		t->val = v;
		t->next = head;
		head = t;
	}
	void InsertAtE(int v){
		node* t = new node;
		t->val = v;
		t->next = nullptr;
		if(isEmpty()){
			head = t;
			return;
		}
		node* temp = head;
		while(temp->next){
			temp = temp->next;
		}
		temp->next = t;
	}
	node* search(int m){
		node* temp = head;
		while(temp){
			if(temp->val == m) return temp;
			temp = temp->next;
		}
		return nullptr;
	}
	void insertA(int a, int v){
		node* temp = search(a);
		if(temp){
			node* t = new node;
			t->val = v;
			t->next = temp->next;
			temp->next = t;
		}
	}
	void insertB(int a, int v){
		node* temp = search(a);
		if(temp){
			if(temp == head){
				InsetAtB(v);
				return;
			}
			node* k = head;
			while(k->next != temp) k = k->next;
			node* t = new node;
			t->val = v;
			t->next = temp;
			k->next = t;
		}
	}
	void deFB(){
		if(!isEmpty()){
			node* t = head;
			head = head->next;
			delete t;
		}
	}
	void deFE(){
		if(!isEmpty()){
			if(head->next == nullptr){
				deFB();
				return;
			}
			node* temp = head;
			while(temp->next->next) temp = temp->next;
			delete temp->next;
			temp->next = nullptr;

		}
	}
	void DeS(int m){
		node* t = search(m);
		if(t){
			if(t == head){
				deFB();
				return;
			}
			if(t->next == nullptr){
				deFE();
				return;
			}
			node* temp = head;
			while(temp->next != t) temp = temp->next;
			temp->next = t->next;
			delete t;
		}
	}
	void traverse(){
		node* temp = head;
		while(temp){
			cout << temp->val << " ";
			temp = temp->next;
		}
		cout << endl;
	}
	void reverseT(node* t){
		if(t){
			reverseT(t->next);
			cout << t->val << endl;
		}
	}
	node* getH(){
		return head;
	}
private:
	node* head;
};
