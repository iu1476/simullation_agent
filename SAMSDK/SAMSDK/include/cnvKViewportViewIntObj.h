/* -*- mode: c++ -*- */
#ifndef cnvKViewportViewIntObj_h
#define cnvKViewportViewIntObj_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <g3dCamera.h>

//
// Forward declarations 
//
class cnvKViewportViewIntObj;
class smgSceneManagerRole;
class omuPrimTuple;
class omuPrimitive;
class smgScene;


//
// Class definition
//

class cnvKViewportViewIntObj : public  omuInterfaceObj
{
public:
    cnvKViewportViewIntObj(const omuShortcut&, int nViewportId, const QString& layerName);
    ~cnvKViewportViewIntObj();

    virtual omuPrimitive* Copy() const;
    //  nedded to support cow_List of omu primitive cows

    static const char* TypeName();
    // Return the type name of this class (used for dynamic typing). 
    // Non inlined because it *should* save a little memory if there 
    // are alot of clients for this type.

// view attributes (read only) 

    omuPrimitive* GetNearPlane();
    omuPrimitive* GetFarPlane();
    omuPrimitive* GetWidth();
    omuPrimitive* GetHeight();
    omuPrimitive* GetProjection();
    omuPrimitive* GetMovieMode();
    omuPrimitive* GetFarPlaneMode();
    omuPrimitive* GetFieldOfView();
    omuPrimitive* GetCameraPosition();
    omuPrimitive* GetCameraUpVector();
    omuPrimitive* GetCameraTarget();
    omuPrimitive* GetViewOffsetX();
    omuPrimitive* GetViewOffsetY();
    omuPrimitive* GetLayerXForm();

    omuPrimitive* GetDOScreenWidth();
    omuPrimitive* GetDOScreenHeight();

    omuPrimitive* GetViewVector();
    // deprecated ? (andrade@hks.com, 2000/Jul/26)

// view methods
    omuPrimitive* SetRotationCenter(omuArguments& args);
    omuPrimitive* SetValues(omuArguments&);

    omuPrimitive* Pan(omuArguments&);
    omuPrimitive* Push(omuArguments&);
    omuPrimitive* Rotate(omuArguments&);
    omuPrimitive* Zoom(omuArguments&);
    omuPrimitive* ZoomRectangle(omuArguments&);
    omuPrimitive* FitView(omuArguments&);
    omuPrimitive* Next(omuArguments&);
    omuPrimitive* Previous(omuArguments&);

    omuPrimitive* ApplyView(omuArguments&);
    omuPrimitive* SetViewPoint(omuArguments&);
    omuPrimitive* SetPreciseView(omuArguments&);
    omuPrimitive* SetProjection(omuArguments&);

    omuPrimitive* SetLayerXForm(omuArguments&);

    omuPrimitive* OldCameraUsage(omuArguments&);

    omuPrimitive* PrintScreenToPath(omuArguments&);

private:
    smgScene* GetScenePtr() const;
    smgSceneManagerRole& m_rSceneManagerRole; // 584, 73
    // Retrieves a pointer to the scene for the viewport & layer
    // to which this object is attached to.
    g3dCamera GetCamera() const;
    // Retrieves a pointer to the camera being used on the scene for 
    // the viewport & layer to which this object is attached to.

    int m_nViewportId; // 592, 148
    QString m_strLayerName; // 600, 75; 608, 76
};

#endif  // #ifdef cnvKViewportViewIntObj_h