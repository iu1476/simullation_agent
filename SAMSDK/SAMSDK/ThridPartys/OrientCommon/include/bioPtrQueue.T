/* -*- mode: c++ -*- */
#ifndef bioPtrQueue_T
#define bioPtrQueue_T

#include <bioPtrQueue.h>

template <class T>
bioPtrQueue<T>::bioPtrQueue(size_t count)
	: lastinnode(count ? count - 1 : 0)
{
	firstnode = 0;
	lastnode = 0;
}

template <class T>
int bioPtrQueue<T>::isEmpty() const
{
	return firstnode == 0;
}


template <class T>
T*& bioPtrQueue<T>::first() const
{
	if (lastinnode)
		return ((ManyPerNode*)firstnode)->val[((ManyPerNode*)firstnode)->firstval];
	else
		return ((OnePerNode*)firstnode)->val[0];
}

template <class T>
bioPtrQueue<T>& bioPtrQueue<T>::push(T*& val)
{
	// todo
	Node* tmp = 0;
	if (lastinnode)
	{
		ManyPerNode* node = (ManyPerNode*)lastnode;
		if (node && node->nextval <= lastinnode)
		{
			((ManyPerNode*)node)->val[((ManyPerNode*)node)->nextval] = val;
			++node->nextval;
		}
		else
		{
			tmp = (Node*)malloc(sizeof(ipcMsgInfo) * lastinnode + sizeof(ManyPerNode));
			((ManyPerNode*)tmp)->firstval = 0;
			((ManyPerNode*)tmp)->nextval = 1;
			((ManyPerNode*)tmp)->val[0] = val;
		}
	}
	else
	{
		tmp = (Node*)malloc(sizeof(OnePerNode));
		((OnePerNode*)tmp)->val[0] = val;
	}

	if (tmp)
	{
		tmp->nextnode = 0;
		if (lastnode)
			lastnode->nextnode = tmp;
		else
			firstnode = tmp;
		lastnode = tmp;
	}
	return *this;
}

template <class T>
bioPtrQueue<T>& bioPtrQueue<T>::pull()
{
	// todo

	Node* node = firstnode;

	if (lastinnode)
	{
		++((ManyPerNode*)firstnode)->firstval;
		if (((ManyPerNode*)node)->firstval < ((ManyPerNode*)node)->nextval)
			return *this;
	}

	if (node)
	{
		firstnode = node->nextnode;
		if (!node->nextnode)
			lastnode = 0;
		free(node);
	}

	return *this;
}

#endif  /*bio_PtrQueue_h*/
