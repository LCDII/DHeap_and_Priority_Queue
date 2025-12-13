#pragma once
#include"DHeap.h"

template<class T = int, int D = 3>
class PriorityQueue
{
public:
	virtual T top() = 0;
	virtual T peek() = 0;
	virtual void insert(T element, double priority) = 0;
	virtual void remove(T element) = 0;
	virtual void update(T element, double newPriority) = 0;
	virtual int getSize() = 0;
};



template<class T = int, int D = 3>
class MinPriorityQueue : public PriorityQueue<T, D>
{
	int size;
	DMinHeap<T, D> storage;
public:
	MinPriorityQueue() : size(0)
	{

	}
	MinPriorityQueue(T* array, int sz)
	{
		storage.heapify(array, sz);
	}
	MinPriorityQueue(vector<T> array)
	{
		storage.heapify(array);
	}
	virtual T top()
	{
		size--;
		return storage.top();
	}
	virtual T peek()
	{
		return storage.peek();
	}
	virtual void insert(T element, double priority)
	{
		size++;
		return storage.insert(element, priority);
	}
	virtual void remove(T element)
	{
		size--;
		storage.remove(element);
	}
	virtual void update(T element, double newPriority)
	{
		storage.update(element, newPriority);
	}
	virtual int getSize()
	{
		return size;
	}
};

template<class T = int, int D = 3>
class MaxPriorityQueue : public PriorityQueue<T, D>
{
	int size;
	DMaxHeap<T, D> storage;
public:
	MaxPriorityQueue() : size(0)
	{

	}
	MaxPriorityQueue(T* array, int sz)
	{
		storage.heapify(array, sz);
	}
	MaxPriorityQueue(vector<T> array)
	{
		storage.heapify(array);
	}
	
	virtual T top()
	{
		size--;
		return storage.top();
	}
	virtual T peek()
	{
		return storage.peek();
	}
	virtual void insert(T element, double priority)
	{
		size++;
		return storage.insert(element, priority);
	}
	virtual void remove(T element)
	{
		size--;
		storage.remove(element);
	}
	virtual void update(T element, double newPriority)
	{
		storage.update(element, newPriority);
	}
	virtual int getSize()
	{
		return size;
	}
};