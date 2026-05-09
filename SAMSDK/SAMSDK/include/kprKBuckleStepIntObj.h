/* -*- mode: c++ -*- */
#ifndef kprKBuckleStepIntObj_h
#define kprKBuckleStepIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kprKBuckleStepIntObj.h
//
// Description:  BuckleStep interface object.
//

// Includes

// Begin Local Includes

#include <kprKAnalysisStepIntObj.h>

// Forward declarations 

class kprCBuckleStep;

// Class definition

class kprKBuckleStepIntObj: public kprKAnalysisStepIntObj
{
  public:

    // Construct with mdb.model['name'].step['name'] context

    kprKBuckleStepIntObj(
        const basNewModelShortcut&, const kprKStepShortcut&);
   ~kprKBuckleStepIntObj();
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    // Method functions

    omuPrimitive* SetParameters(omuArguments&);

    // Member functions

    omuPrimitive* GetNumEigen();
    omuPrimitive* GetMaxEigen();
    omuPrimitive* GetVectors();
    omuPrimitive* GetIterations();
    omuPrimitive* GetEigensolver();
    omuPrimitive* GetMaxBlocks();
    omuPrimitive* GetBlockSize();
    omuPrimitive* GetMinEigen();

  protected:

    const kprCBuckleStep& ConstGetBuckleStep() const;

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[9];
};


#endif  // #ifdef kprKBuckleStepIntObj_h
