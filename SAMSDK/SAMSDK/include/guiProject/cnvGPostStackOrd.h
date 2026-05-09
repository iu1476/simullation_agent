/* -*- mode: c++ -*- */
#ifndef cnvGPostStackOrd_h
#define cnvGPostStackOrd_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/

//
// Forward Declarations
//

class cnvGData;
class cnvGPostStackOrd;
class cnvGViewport;

//
// Includes
//


// Begin local includes 
#include <cowListInt.h>

class cnvGPostStackOrd
{
public:
    //  constructor/destructor
    cnvGPostStackOrd();

    ~cnvGPostStackOrd();

    // posting manipulation methods

    //mo to be raised, rest of stk ord unchanged
    void RaiseMO(const cnvGViewport&);

    //mo to be lowered, rest of stk ord unchanged
    void LowerMO(const cnvGViewport&);

    //new mo to be added to top of stack 
    // clnt data deleted when posting deleted
    void AddMO(cnvGViewport&, cnvGData*);

    //mo to be removed from stack  
    void RemoveMO(const cnvGViewport&);

    //return mo given mo id
    cnvGViewport* FindMO(int)const;

    //return next mo given mo *
    cnvGViewport* GetNextMO(cnvGViewport*)const;

    //return previous mo given mo *
    cnvGViewport* GetPrevMO(cnvGViewport*)const;

    //returns true if MO on top of stack 
    int MOonTop(const cnvGViewport&) const;

    //returns true if MO on top of stack 
    int MOonBottom(const cnvGViewport&) const;

    //return index in stack given mo
    int Index(cnvGViewport&)const;

    //return index in stack given mo id
    int Index(int)const;

    //returns number of mo's in stack
    int Depth()const;
    
    //  temporary debug methods
    void PrintStack() const;

    void PrintBackStack() const;

    cowListInt ViewIds() const;

    // clnt data which is deleted when posting deleted
    bool IsDataValid(cnvGData*)const;

private:

    // explicitly not provided
    cnvGPostStackOrd(const cnvGPostStackOrd&);

    // explicitly not provided
    cnvGPostStackOrd& operator=(const cnvGPostStackOrd&);

    struct PostStackNode
    {
        cnvGViewport* post; // 0, 0
        cnvGData* data; // 8, 1
        PostStackNode* next; // 16, 2
        PostStackNode* prev; // 24, 3
    };
private:


    PostStackNode* top; // 0, 0
    PostStackNode* bottom; // 8, 1
    int            depth; // 16, 4

    // private utility method to find the node that contains specific MO

    //mo to be found returns ptr to node with mo 
    PostStackNode* FindMO(const cnvGViewport&) const;
};

#endif /*cnvGPostStackOrd_h*/