/* -*- mode: c++ -*- */
#ifndef gruList_h
#define gruList_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes


//
// Forward declarations
//

class gruList
{
public:

    gruList();
    ~gruList();

    /////////////
    // Basic
    void Clear();
    void Append(void*);

    /////////////
    // DNOTE: 'cp' stands for current position. cp begins at 0
    int GetCP() const;      // returns -1 if length == 0
    int GetLength() const;

    /////////////
    // Traversal:
    void Rewind();
    void Next();
    void Prev();

    /////////////
    // These are sensitive to the current position
    void Insert(void*);       // Inserts at cp (or front if cp == -1)
    void  SetObject(void*);   // DNOTE: Asserts (cp != -1)
    void* GetObject() const;  // DNOTE: Asserts (cp != -1)

    /////////////
    // Map
    void Map(void (*f)(void*)) const;

private:

    struct Node
    {
        Node() : object(0), next(this), prev(this) {}

        void* object;
        Node* next;
        Node* prev;
    };

    Node* head;  // list head (a dummy node)
    Node* tail;  // list tail (a dummy node)
    Node* cur;   // current position

    int      len;
    int      cp;

    /////////////////
    // Hidden
    gruList(const gruList&);
    gruList& operator=(const gruList&);
    int operator==(const gruList&) const;
    int operator!=(const gruList&) const;
};

#endif  // #ifdef gruList_h