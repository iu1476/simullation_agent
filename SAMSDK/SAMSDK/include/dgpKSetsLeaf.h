/* -*- mode: c++ -*- */

#ifndef dgpKSetsLeafh
#define dgpKSetsLeafh

//
// Begin local includes
//

#include <expLeaf.h>
#include <rgnCRegionList.h>

//
// SECTION: Forward declarations
//
class  omuArguments;
class  expLeafState;

//
// SECTION: Class definition
//

class dgpKSetsLeaf : public expLeaf
{
public:
    dgpKSetsLeaf(omuArguments&);
    dgpKSetsLeaf(const dgpKSetsLeaf&);
    ~dgpKSetsLeaf();

    bool operator==(const expLeaf& rhs);
    bool operator!=(const expLeaf& rhs);

    virtual expLeaf* Copy() const;

    virtual omuPrimitive* AsPrim() const;

    virtual void Process(expLeafState* leafState, expActionEnm);

    omuPrimitive* SetList();

private:

    void ProcessArgs(omuArguments&, cowListString&);

    rgnCRegionList mregionList;

    dgpKSetsLeaf();
    const dgpKSetsLeaf& operator=(const dgpKSetsLeaf& leaf);
};

#endif // #ifndef dgpKSetsLeafh