#pragma once
#include<vector>
#include<utility>
#include<unordered_map>
using namespace std;

template<class T = int, int D = 3>
class DHeap
{
public:

	virtual ~DHeap() = default;

	virtual T top() = 0;
	virtual T peek() = 0;
	virtual void insert(T element, double priority) = 0;
	virtual void remove(T element) = 0;
	virtual bool contains(T element) = 0;
	virtual void update(T element, double newPriority) = 0;
	virtual void heapify(vector<T> array) = 0;
	virtual void heapify(T* array, int sz) = 0;
};


template<class T = int, int D = 3>
class DMaxHeap : public DHeap<T, D>
{
	vector<pair<T, double>> pairs; //Conceptually, this is a tree, but we keep the pairs in an array and calculate the parents and children using a formula

	int getParentIndex(int index)
	{
		return (index - 1) / D;
	}
	int firstLeafIndex()//check each tree level from root and finds first leaf
	{
		if (static_cast<int>(pairs.size()) - 2 < 0)
		{
			return 0;
		}
		return (pairs.size() - 2) / D + 1;
	}
	int getIndexOfHighestPriorityChild(int index)
	{	
		int indexOfHighestPriorityChild = 0;
		int hightstPriority = 0;
		if(index == 0)
		{
			int amountOfIterations = D + index > pairs.size() - index - 1 ? pairs.size() - index : D;
			for (size_t i = 1; i < amountOfIterations; i++)
			{
				if (pairs[index + i].second > hightstPriority) // second is Priority
				{
					hightstPriority = pairs[index + i].second;
					indexOfHighestPriorityChild = index + i;
				}
			}
		}
		else
		{
			for (size_t i = 1; i < D + index > pairs.size() - index - 1 ? pairs.size() - index : D; i++)
			{
				if (pairs[index + D + i].second > hightstPriority) // second is Priority
				{
					hightstPriority = pairs[index+ D - 1 + i].second;
					indexOfHighestPriorityChild = index+ D - 1 + i;
				}
			}
		}
		return indexOfHighestPriorityChild;
	}


	void bubbleUp(int ind = pairs.size() - 1)//moves Node up the tree
	{
		pair<T, double> current = pairs[ind];
		while (ind > 0)
		{
			int parentIndex = getParentIndex(ind);
			if (pairs[parentIndex].second < current.second)
			{
				pairs[ind] = pairs[parentIndex];
				ind = parentIndex;
			}
			else
				break;
		}
		pairs[ind] = current;
	}

	void pushDown(int ind = 0)
	{
		pair<T, double> current = pairs[ind];
		while (ind < firstLeafIndex())
		{
			int childIndex = getIndexOfHighestPriorityChild(ind);
			if (pairs[childIndex].second > current.second)
			{
				pairs[ind] = pairs[childIndex];
				ind = childIndex;
			}
			else
				break;
		}
		pairs[ind] = current;
	}

	int getIndexOfElement(T element)
	{
		for (pair<T, double> tmp : pairs)
		{
			if (tmp.first == element)
				return tmp.second;
		}
		return -1;
	}

public:
	DMaxHeap()
	{

	}
	DMaxHeap(const DMaxHeap& other) : pairs(other.pairs)
	{
		
	}
	DMaxHeap& operator=(const DMaxHeap& other)
	{
		if (this != &other)
		{
			pairs = other.pairs;
		}
		return *this;
	}

	DMaxHeap(DMaxHeap&& other) noexcept : pairs(move(other.pairs))
	{
	}

	DMaxHeap& operator=(DMaxHeap&& other) noexcept
	{
		if (this != &other)
		{
			pairs = move(other.pairs);
		}
		return *this;
	}

	T top()
	{
		if (pairs.empty()) throw - 1;
		pair<T, double> tmp = pairs.back();

		pair<T, double> p = pairs[0];
		pairs[0] = tmp;
		pairs.erase(--pairs.end());
		if(!pairs.empty())
			pushDown();
		return p.first;
	}

	T peek()
	{
		return pairs[0].first;
	}

	void insert(T element, double priority)
	{
		if (contains(element))
			throw - 1;
		pair<T, double> tmp(element, priority);
		pairs.push_back(tmp);
		bubbleUp(pairs.size() - 1);
	}
	void remove(T element)
	{
		if (pairs.empty()) throw - 1;
		pair<T, double> tmp = pairs.back();
		pairs[getIndexOfElement(element)] = tmp;
		pairs.erase(--pairs.end());
		if (!pairs.empty())
			pushDown();
	}
	bool contains(T element)
	{
		return getIndexOfElement(element) >= 0;
	}
	void update(T element, double newPriority)
	{
		int index = getIndexOfElement(element);
		if (index >= 0)
		{
			int oldPriority = pairs[index].second;
			if (oldPriority == newPriority) return;
			pairs[index] = pair<T, double>(element, newPriority);
			if (newPriority < oldPriority)
				bubbleUp(index);
			else if (newPriority > oldPriority)
				pushDown(index);
		}
		else
		{
			throw - 1;
		}
	}

	void heapify(vector<T> array)
	{

	}
	void heapify(T* array, int sz)
	{

	}
};





template<class T = int, int D = 3>
class DMinHeap : public DHeap<T, D>
{
	vector<pair<T, double>> pairs; //Conceptually, this is a tree, but we keep the pairs in an array and calculate the parents and children using a formula

	int getParentIndex(int index)
	{
		return (index - 1) / D;
	}
	int firstLeafIndex()//check each tree level from root and finds first leaf
	{
		if (static_cast<int>(pairs.size()) - 2 < 0)
		{
			return 0;
		}
		return (pairs.size() - 2) / D + 1;
	}
	int getIndexOfHighestPriorityChild(int index)
	{
		int indexOfHighestPriorityChild = pairs[index].second;
		int hightstPriority = pairs[index].second;
		if (index == 0)
		{
			int amountOfIterations = D + index > pairs.size() - index - 1 ? pairs.size() - index  : D;
			for (size_t i = 1; i < amountOfIterations; i++)
			{
				if (pairs[index + i].second < hightstPriority) // second is Priority
				{
					hightstPriority = pairs[index + i].second;
					indexOfHighestPriorityChild = index + i;
				}
			}
		}
		else
		{
			for (size_t i = 1; i < D + index > pairs.size() - index - 1 ? pairs.size() - index : D; i++)
			{
				if (pairs[index + D + i].second < hightstPriority) // second is Priority
				{
					hightstPriority = pairs[index + D - 1 + i].second;
					indexOfHighestPriorityChild = index + D - 1 + i;
				}
			}
		}
		return indexOfHighestPriorityChild;
	}


	void bubbleUp(int ind = pairs.size() - 1)//moves Node up the tree
	{
		pair<T, double> current = pairs[ind];
		while (ind > 0)
		{
			int parentIndex = getParentIndex(ind);
			if (pairs[parentIndex].second > current.second)
			{
				pairs[ind] = pairs[parentIndex];
				ind = parentIndex;
			}
			else
				break;
		}
		pairs[ind] = current;
	}

	void pushDown(int ind = 0)
	{
		pair<T, double> current = pairs[ind];
		while (ind < firstLeafIndex())
		{
			int childIndex = getIndexOfHighestPriorityChild(ind);
			if (pairs[childIndex].second < current.second)
			{
				pairs[ind] = pairs[childIndex];
				ind = childIndex;
			}
			else
				break;
		}
		pairs[ind] = current;
	}

	int getIndexOfElement(T element)
	{
		for (int i = 0; i < pairs.size(); i++)
		{
			if (pairs[i].first == element)
				return i;
		}
		return -1;
	}

public:
	DMinHeap()
	{

	}
	DMinHeap(const DMinHeap& other) : pairs(other.pairs)
	{

	}

	DMinHeap& operator=(const DMinHeap& other)
	{
		if (this != &other)
		{
			pairs = other.pairs;
		}
		return *this;
	}

	// Конструктор перемещения
	DMinHeap(DMinHeap&& other) noexcept : pairs(move(other.pairs))
	{
	}

	// Оператор присваивания перемещением
	DMinHeap& operator=(DMinHeap&& other) noexcept
	{
		if (this != &other)
		{
			pairs = move(other.pairs);
		}
		return *this;
	}

	T top()
	{
		if (pairs.empty()) throw - 1;
		pair<T, double> tmp = pairs.back();

		pair<T, double> p = pairs[0];
		pairs[0] = tmp;
		pairs.erase(--pairs.end());
		if (!pairs.empty())
			pushDown();
		return p.first;
	}

	T peek()
	{
		return pairs[0].first;
	}

	void insert(T element, double priority)
	{
		if (contains(element))
			throw - 1;
		pair<T, double> tmp(element, priority);
		pairs.push_back(tmp);
		bubbleUp(pairs.size() - 1);
	}
	void remove(T element)
	{
		if (pairs.empty()) throw - 1;
		pair<T, double> tmp = pairs.back();
		pairs[getIndexOfElement(element)] = tmp;
		pairs.erase(--pairs.end());
		if (!pairs.empty())
			pushDown();
	}
	bool contains(T element)
	{
		return getIndexOfElement(element) >= 0;
	}
	void update(T element, double newPriority)
	{
		int index = getIndexOfElement(element);
		if (index >= 0)
		{
			int oldPriority = pairs[index].second;
			if (oldPriority == newPriority) return;
			pairs[index] = pair<T, double>(element, newPriority);
			if (newPriority > oldPriority)
				bubbleUp(index);
			else if (newPriority < oldPriority)
				pushDown(index);
		}
		else
		{
			throw - 1;
		}
	}

	void heapify(vector<T> array)
	{
		int currentIndex = firstLeafIndex()-1;
		
	}
	void heapify(T* array, int sz)
	{

	}
};
