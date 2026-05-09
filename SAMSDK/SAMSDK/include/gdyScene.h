/* -*- mode: c++ -*- */
#ifndef gdyScene_h
#define gdyScene_h

//
// Begin Local Includes
//
#include <gdyBaseScene.h>
#include <typTypeTag.h>

//
// Constants
//

//
// Forward Declarations
//
class ftrPrimaryObject;
class g3dBoundingVolume;
class gdyDisplayRep;
class gdyEditor;
class gslBBox;

//
// Class definition
//

class gdyScene : public gdyBaseScene
{
public:
    // Constructor, Destructor
    gdyScene(int vp);
    gdyScene(int vp, const QString& layerName, const gdyScene& copy);
    virtual ~gdyScene();

    // Type identification (not for messaging)
    virtual typTypeTag      DynTypeId() const;
    static typTypeTag       TypeId();

    // These methods must be implemented by the Module in order for
    // Toolset to work.

    virtual const ftrPrimaryObject* GetPrimaryObject() const = 0;
    gdyEditor* GetGdyEditor() const;
    gdyEditor* Editor();

	void SetDisplayOptions(const sesCDisplayOptions&);
    gdyDisplayRep* GetDisplayRepresentation() const;

    // for sketcher toolset
    virtual void ClearScene() = 0; // clear display

    // for feature toolset
    void UpdateTimestamp();
    virtual void UpdateScene() = 0;
    virtual void RefreshScene() = 0;
    virtual QString InstanceName(int instId) const;

    bool IsFlatInZ(const gslBBox& box)const;

    static gdyScene* GetCurrentScene(bool force = true);
    sesCRenderStyleEnm GetRenderStyle() { return _displayOptions.GetRenderStyle(); }

protected:

    gdyEditor* _editor; // 1216, 152
    gdyDisplayRep* _displayRep; // 1224, 153

};

#endif  // #ifdef gdyScene_h