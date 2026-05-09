/* -*- mode: c++ -*- */
#ifndef ifrSurfaceDefinitionIntObj_h
#define ifrSurfaceDefinitionIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: ifrSurfaceDefinitionIntObj
// 
// Description:  Provide python interface to parsed Surface Definition keyword
//

// Begin Local Includes

#include <inpKeyword.h>
#include <ifrKeywordIntObj.h>
#include <inpElement.h>
#include <inpMSurfaceMap.h>

// Forward declarations

// Class definition

class ifrSurfaceDefinitionIntObj : public ifrKeywordIntObj
{
public:

    ifrSurfaceDefinitionIntObj(const omuShortcut&,
        const inpKeyword& processedKeyword,
        const inpElementMap& emap,
        const inpMSurfaceMap& surfDefs,
        const cowListString& parentContext);
    virtual ~ifrSurfaceDefinitionIntObj();

    static const char* TypeName();  // Used for dynamic typing.

    bool IsPartInstanceSurface() const;
    bool IsAssemblyInstanceSurface() const;
    QString SurfaceName() const;
    bool SurfaceIsInternal() const;
    const inpElementMap& ConstGetElementMap() const;
    const inpMapInt2Element& ConstGetPartInstanceElementMap() const;
    const inpMPartInstanceSurface& ConstGetPartInstanceSurface() const;
    const inpMAssemblyInstanceSurface& ConstGetAssemblyInstanceSurface() const;

    virtual omuPrimitive* Copy() const;

private:

    inpElementMap elementMap;
    inpMSurfaceMap surfaceDefinitions;
};


#endif  // #ifdef ifrSurfaceDefinitionIntObj_h