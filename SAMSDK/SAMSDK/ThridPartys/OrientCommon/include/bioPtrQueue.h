/* -*- mode: c++ -*- */
#ifndef bioPtrQueue_h
#define bioPtrQueue_h

#ifdef InterfacePragma
#pragma interface
#endif  /*InterfacePragma*/

#include <sys/types.h>

// Begin local includes

template <class T> class bioPtrQueue
{
public:
    bioPtrQueue(size_t = 0);

private:
    bioPtrQueue(const bioPtrQueue<T>&); // not implemented!

    bioPtrQueue<T>& operator=(const bioPtrQueue<T>&); // not implemented!

public:
    struct Node
    {
        Node* nextnode;
    };

    struct OnePerNode
        : public Node
    {
        T* val[1];
    };

    struct ManyPerNode : public Node
    {
        size_t firstval;
        size_t nextval;
        T* val[1];
    };

public:
    int isEmpty() const;

    T*& first() const;

    bioPtrQueue<T>& push(T*&);    // adds value at rear

    bioPtrQueue<T>& pull();       // remove value at front

private:
    Node* firstnode;
    Node* lastnode;
    const size_t lastinnode;
};

#define BIOPTRQUEUE_DECL(TYPE, NAME)\
typedef bioPtrQueue<TYPE> NAME;

#endif  /*bio_PtrQueue_h*/