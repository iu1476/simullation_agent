/* -*- mode: c++ -*- */
#ifndef ifrRegionFragment_h
#define ifrRegionFragment_h

///////////////////////////////////////////////////////////////////////////////
//
// Class Name: ifrRegionFragment
// 
// Description:  Attach keyword commands to the region
//

// Forward declarations

class omuPrimitive;
class omuArguments;

// Begin Local Includes

#include <ftrPrimaryObjFragment.h>

#include <rgnCTypes.h>

// Class definition

class ifrRegionFragment : public ftrPrimaryObjFragment
{
public:

    ifrRegionFragment();
    ~ifrRegionFragment();
    virtual omuPrimitive* Copy() const;

    omuPrimitive* NodeSetFromKeyword(omuArguments&);
    omuPrimitive* NodeSetFromSurfaceKeyword(omuArguments&);
    omuPrimitive* ElementSetFromKeyword(omuArguments&);
    omuPrimitive* MeshSurfaceFromKeyword(omuArguments&);

private:
    int GetElemIndex(ftrPrimaryObject&, const QString&, const int);

    void CheckClientData(); // Set primary object info    
    ftrPrimaryObjShortcut _primaryObjShortcut;
    ftrPrimaryObject* _primaryObj;
};


#endif  // #ifdef ifrRegionFragment_h
