/* -*- mode: c++ -*- */
#ifndef ifrPartIntObj_h
#define ifrPartIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: ifrPartIntObj
// 
// Description:  Provide python interface to parsed part keyword
//

// Begin Local Includes

#include <inpKeyword.h>
#include <inpMSetMap.h>
#include <inpMSurfaceMap.h>
#include <inpCoord.h>
#include <inpElement.h>
#include <ifrKeywordIntObj.h>

// Forward declarations

// Class definition

class ifrPartIntObj : public ifrKeywordIntObj
{
public:

    ifrPartIntObj(const omuShortcut&,
        const inpKeyword& processedKeyword,
        const inpMSetMap& nsets,
        const inpMSetMap& elsets,
        const inpMSurfaceMap& surfaces,
        const inpCoordMap& nodeMap,
        const inpElementMap& elemMap,
        const cowListString& parentContext);
    virtual ~ifrPartIntObj();

    static const char* TypeName();  // Used for dynamic typing.

    QString PartName() const;
    const inpCoordMap& ConstGetCoordMap() const;
    const inpElementMap& ConstGetElementMap() const;
    bool IsDeformable() const;
    bool IsRigidBody() const;
    bool IsRigidSurface() const;
    bool IsAcousticField() const;

    virtual omuPrimitive* GetSuboption() const;
    virtual omuPrimitive* Copy() const;

private:
    inpMSetMap nsets;
    inpMSetMap elsets;
    inpMSurfaceMap surfaces;
    inpCoordMap nodeMap;
    inpElementMap elemMap;
};


#endif  // #ifdef ifrPartIntObj_h