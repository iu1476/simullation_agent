/* -*- mode: c++ -*- */
#ifndef ifrInstanceIntObj_h
#define ifrInstanceIntObj_h

// Begin Local Includes

#include <inpKeyword.h>
#include <inpMSetMap.h>
#include <inpMSurfaceMap.h>
#include <inpCoord.h>
#include <inpElement.h>
#include <inpTransformationMap.h>
#include <ifrKeywordIntObj.h>
#include <gslMatrix.h>

// Forward declarations

// Class definition

class ifrInstanceIntObj : public ifrKeywordIntObj
{
public:

    ifrInstanceIntObj(const omuShortcut&,
        const inpKeyword& processedKeyword,
        const inpMSetMap& nsets,
        const inpMSetMap& elsets,
        const inpMSurfaceMap& surfaces,
        const inpCoordMap& nodeMap,
        const inpElementMap& elemMap,
        const inpTransformationMap& transMap,
        const cowListString& parentContext);
    virtual ~ifrInstanceIntObj();

    static const char* TypeName();  // Used for dynamic typing.

    QString InstanceName() const;
    QString PartName() const;
    const inpCoordMap& ConstGetCoordMap() const;
    const inpElementMap& ConstGetElementMap() const;
    const gslMatrix& ConstGetTranformation() const;
    bool IsDeformable() const;
    bool IsRigidBody() const;
    bool IsRigidSurface() const;

    virtual omuPrimitive* GetSuboption() const;
    virtual omuPrimitive* Copy() const;

private:

    inpMSetMap nsets;
    inpMSetMap elsets;
    inpMSurfaceMap surfaces;
    inpCoordMap nodeMap;
    inpElementMap elemMap;
    gslMatrix m_transformation;
};


#endif  // #ifdef ifrInstanceIntObj_h