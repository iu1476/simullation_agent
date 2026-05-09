/* -*- mode: c++ -*- */
#ifndef cnvKSavedViewIntObj_h
#define cnvKSavedViewIntObj_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <g3dTypes.h>

//
// Forward declarations 
//
class cnvKSavedViewIntObj;
class omuPrimTuple;
class omuPrimitive;


//
// Class definition
//

class cnvKSavedViewIntObj : public  omuInterfaceObj
{
public:
    cnvKSavedViewIntObj(const omuShortcut&, g3dSavedViewIdEnum eViewId);
    ~cnvKSavedViewIntObj();

    virtual omuPrimitive* Copy() const;
    //  needed to support cow_List of omu primitive cows

    static const char* TypeName();
    // Return the type name of this class (used for dynamic typing). 
    // Non inlined because it *should* save a little memory if there 
    // are alot of clients for this type.
    // 
    // view attributes (read only)
    omuPrimitive* GetName();
    omuPrimitive* GetNearPlane();
    omuPrimitive* GetFarPlane();
    omuPrimitive* GetWidth();
    omuPrimitive* GetHeight();
    omuPrimitive* GetProjection();
    omuPrimitive* GetCameraPosition();
    omuPrimitive* GetCameraUpVector();
    omuPrimitive* GetCameraTarget();
    omuPrimitive* GetViewOffsetX();
    omuPrimitive* GetViewOffsetY();
    omuPrimitive* GetAutoFit();
    omuPrimitive* GetTransform();

    // Retrieval function
    g3dSavedViewIdEnum GetViewId() const { return m_eSavedViewId; }

private:
    g3dSavedViewIdEnum m_eSavedViewId;
};

#endif  // #ifdef cnvKSavedViewIntObj_h