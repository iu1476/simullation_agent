/* -*- mode: c++ -*- */
#ifndef ifrStepIntObj_h
#define ifrStepIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: ifrStepIntObj
// 
// Description:  Provide python interface to parsed step keyword
//

// Begin Local Includes

#include <inpCoord.h>
#include <inpElement.h>
#include <inpKeyword.h>
#include <ifrKeywordIntObj.h>
#include <inpMSetMap.h>
#include <inpMSurfaceMap.h>

// Forward declarations

// Class definition

class ifrStepIntObj : public ifrKeywordIntObj
{
public:

    ifrStepIntObj(const omuShortcut&,
        const inpKeyword& processedKeyword,
        const inpMSetMap& nsets,
        const inpMSetMap& elsets,
        const inpCoordMap& nodeMap,
        const inpElementMap& elemMap,
        const cowListString& parentContext);
    virtual ~ifrStepIntObj();

    static const char* TypeName();  // Used for dynamic typing.

    virtual omuPrimitive* GetSuboption() const;
    virtual omuPrimitive* Copy() const;

private:

    inpMSetMap nsets;
    inpMSetMap elsets;
    inpCoordMap nodeMap;
    inpElementMap elemMap;
};


#endif  // #ifdef ifrStepIntObj_h