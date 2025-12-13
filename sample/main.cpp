#include"DHeap.h"
#include"PriorityQueue.h"
#include<iostream>





int main()
{
	DHeap<int>* heap = new DMinHeap<int>();

	heap->insert(3, 1);
	heap->insert(7, 3);
	heap->insert(5, 2);
	heap->insert(8, 4);

	cout << heap->top()<<endl;
	cout << heap->top() << endl;
	cout << heap->top() << endl;
	cout << heap->top() << endl;
	cout << endl;



	PriorityQueue<int>* q = new MaxPriorityQueue<int>();
	q->insert(3, 1);
	q->insert(7, 3);
	q->insert(5, 2);
	q->insert(8, 4);

	cout << q->top() << endl;
	cout << q->top() << endl;
	cout << q->top() << endl;
	cout << q->top() << endl;

	PriorityQueue<int>* q1 = new MinPriorityQueue<int>();
	q1->insert(3, 1);
	q1->insert(7, 3);
	q1->insert(5, 2);
	q1->insert(8, 4);

	cout << q1->top() << endl;
	cout << q1->top() << endl;
	cout << q1->top() << endl;
	cout << q1->top() << endl;
}