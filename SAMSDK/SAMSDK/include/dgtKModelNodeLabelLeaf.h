/* -*- mode: c++ -*- */

#ifndef dgtKModelNodeLabelLeaf_h
#define dgtKModelNodeLabelLeaf_h

//
// Begin local includes
//
#include <expLeaf.h>
#include <utlBtreeString2ListInt.h>


//
// SECTION: Forward declarations
//
class  expLeafState;

//
// SECTION: Class definition
//

class dgtKModelNodeLabelLeaf : public expLeaf
{
public:
    dgtKModelNodeLabelLeaf();
    dgtKModelNodeLabelLeaf(const dgtKModelNodeLabelLeaf &copy);
    ~dgtKModelNodeLabelLeaf();

    bool  operator==(const expLeaf &rhs);
    bool  operator!=(const expLeaf &rhs);

    // Needed to support copying of expression trees
    virtual  expLeaf *Copy() const;

    virtual omuPrimitive*AsPrim() const;

    void Process(expLeafState *leafState, expActionEnm);

    // Access methods
    utlBtreeString2ListInt &NodeLabelListMap() 
        { return m_nodeLabelListMap; }
    const utlBtreeString2ListInt &NodeLabelListMap() const
        { return m_nodeLabelListMap; }

private:
    const dgtKModelNodeLabelLeaf &operator=(const dgtKModelNodeLabelLeaf &leaf);

    utlBtreeString2ListInt m_nodeLabelListMap;
};

#endif // #ifndef dgtKModelNodeLabelLeaf_h
