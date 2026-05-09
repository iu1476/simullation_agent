/* -*- mode: c++ -*- */

#ifndef depGraphNode_h
#define depGraphNode_h

//
// Includes
//


// Begin local includes

#include <cowMap.h>
#include <omuVarrayInt.h>
//
// Constants
//
//
// Forward Declarations
//
class depGraph;

//
// Class definition
//

enum depColor {
    dep_WHITE,
    dep_GREY,
    dep_BLACK
};

enum depType {
    dep_GEOMETRY,
    dep_TRANSFORM
};


class depGraphNode
{
	
public:

    depGraphNode();
    depGraphNode(int theId, bool ignoreP = false);
    depGraphNode( const depGraphNode &);

    virtual ~depGraphNode();

    void InitializeTraversal();

    // add relationships
    
    bool AddNext(int to);
    bool AddPrevious(int from);

    // remove relationships
    bool RemoveNext(int to);
    bool RemovePrevious(int from);
    
    // for supernode node only
    bool IsSuperNode() const;
    bool AddSubNode(int id);

    void Print(bool qToWIP) const;
    bool IgnoreParent() const{
        return ignoreParent;
    }
public:
    
    int id; // 8, 2
    int surrogateId; // 12, 3
    depType nodeType; // 16, 4

    // list of ids of next nodes (children)
    omuVarrayInt next; // 24
    omuVarrayInt previous;  // 56  

    omuVarrayInt owners; // 88

    // list of subnodes ids in this 
    omuVarrayInt subnodes; // 120
    bool ignoreParent; // 152
    // temporaries
    // used during traversal
    depColor color; // 156, 39
    int timeDiscovered; // 160, 40
    int timeFinished; // 164, 41
};

#endif  // #ifdef depGraphNode_h







