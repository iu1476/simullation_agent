/* -*- mode: c++ -*- */

#ifndef dgbKEnumLeaf_h
#define dgbKEnumLeaf_h

//
// Begin local includes
//
#include <expLeaf.h>

//
// SECTION: Forward declarations
//
class expLeafState;

//
// SECTION: Class definition
//

class dgbKEnumLeaf : public expLeaf
{
public:
    dgbKEnumLeaf(expLeafEnm value);
    dgbKEnumLeaf(const dgbKEnumLeaf& leaf);
    ~dgbKEnumLeaf();

    bool operator==(const expLeaf& rhs);
    bool operator!=(const expLeaf& rhs);

    // Needed to support copying of expression trees
    virtual expLeaf* Copy() const;

    virtual omuPrimitive* AsPrim() const;

    void Process(expLeafState* leafState, expActionEnm);

    // Access methods
    expLeafEnm Value() const { return value; }

private:
    expLeafEnm value; // 104, 26

    void ProcessNode(expLeafState* leafState);
    void ProcessElement(expLeafState* leafState);
    void ProcessSurface(expLeafState* leafState, expActionEnm action);

    void ProcessVert(expLeafState* leafState);
    void ProcessEdge(expLeafState* leafState);
    void ProcessFace(expLeafState* leafState);
    void ProcessCell(expLeafState* leafState);
    void ProcessRefPt(expLeafState* leafState);

    void ProcessDatum(expLeafState* leafState);
    void ProcessConstr(expLeafState* leafState);

    void SetDefaultRepr();

    const dgbKEnumLeaf& operator=(const dgbKEnumLeaf& leaf);
};

#endif // #ifndef dgbKEnumLeaf_h