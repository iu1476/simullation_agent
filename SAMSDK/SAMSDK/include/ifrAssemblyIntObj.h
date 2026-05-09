/* -*- mode: c++ -*- */
#ifndef ifrAssemblyIntObj_h
#define ifrAssemblyIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: ifrAssemblyIntObj
// 
// Description:  Provide python interface to parsed assembly keyword
//

// Begin Local Includes

#include <inpCoord.h>
#include <inpElement.h>
#include <inpKeyword.h>
#include <inpTransformationMap.h>
#include <ifrKeywordIntObj.h>
#include <inpMSetMap.h>
#include <inpMSurfaceMap.h>

// Forward declarations

// Class definition

class ifrAssemblyIntObj : public ifrKeywordIntObj
{
public:

    ifrAssemblyIntObj(const omuShortcut&,
        const inpKeyword& processedKeyword,
        const inpMSetMap& nsets,
        const inpMSetMap& elsets,
        const inpMSurfaceMap& surfaces,
        const inpCoordMap& nodeMap,
        const inpElementMap& elemMap,
        const inpTransformationMap& atransMap,
        const cowListString& parentContext);
    virtual ~ifrAssemblyIntObj();

    static const char* TypeName();  // Used for dynamic typing.

    virtual omuPrimitive* GetSuboption() const;
    virtual omuPrimitive* Copy() const;

private:

    inpMSetMap nsets;
    inpMSetMap elsets;
    inpMSurfaceMap surfaces;
    inpCoordMap nodeMap;
    inpElementMap elemMap;
    inpTransformationMap assemblyTransformations;
};


#endif  // #ifdef ifrAssemblyIntObj_h