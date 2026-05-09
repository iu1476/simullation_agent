/* -*- mode: c++ -*- */
#ifndef gcuScene_h
#define gcuScene_h

//
// Begin Local Includes
//
#include <gdyScene.h>
#include <gslBBox.h>
#include <ftrPrimaryObjShortcut.h>
#include <g3dSphere.h>
#include <typTypeTag.h>
#include <utlBtreeInt2Int.h>

//
// Constants
//

//
// Forward Declarations
//
class ftrFeature;
class ftrFeatureList;
class ftrPrimaryObject;
class g3dBoundingVolume;
class gcuGeomCommandObj;
class gdyDisplayRep;
class gdyEditor;
class gslBBox;
class omiBlkBitVect;

//
// Class definition
//

class gcuScene : public gdyScene
{
public:

    enum InitTemporary 
    {
        InitBaseVar,
        DoNoInitBaseVar
    };

    // Constructor, Destructor
    gcuScene(int vp);
    gcuScene(int vp, const QString& layerName, const gcuScene& copy);
    virtual ~gcuScene();

    // Type identification (not for messaging)
    virtual typTypeTag      DynTypeId() const;
    static typTypeTag       TypeId();

    // These methods must be implemented by the Module in order for
    // Toolset to work.

    virtual const ftrPrimaryObject* GetPrimaryObject() const = 0;
    virtual ftrPrimaryObjShortcut GetPOShortcut() const = 0;
    virtual gcuGeomCommandObj* GetCmdObj(InitTemporary v = DoNoInitBaseVar) = 0;  // client toolsets may choose

        // for sketcher toolset
    virtual void ClearScene() = 0; // clear display

    // for feature toolset
    virtual void UpdateScene() = 0;
    virtual void RefreshScene() = 0;
    virtual QString InstanceName(int instId) const;

    uint DisplayTS() const;
    const ftrFeatureList* ConstGetFeatureList() const;
    QString Name();
    void BuildDLAndRender(gdrRenderer& renderer);
    virtual g3dSphere ComputeExtent() const = 0;

    // Create display model (memory is handed over to the caller)
    gdyDisplayRep* ConstructDisplayRep()const;


protected:

    virtual void InitEditors();
    virtual void InitDefaultCuts();

    // Virtual because cant depend on sktK
    virtual void AppendSketchBBox(gslBBox& bbox) const = 0;

    virtual double GetDGTimeStamp() const = 0;
    virtual void CalculateDGTimeStamp(utlBtreeInt2Int&, uint&) const = 0;

    double GetOptionsTimeStamp() const { return optionsTimestamp; }
    void SetOptionsTimeStamp();

    gcuGeomCommandObj* _cmdObj;// 1232, 154

    void ComputeChangedTS(
        omiBlkBitVect& geoChangedIds,
        omiBlkBitVect& dtmChangedIds,
        omiBlkBitVect& mshChangedIds
    );

    void UpdateDisplayRep(
        gdyDisplayRep*,
        const omiBlkBitVect& geoChangedIds,
        const omiBlkBitVect& dtmChangedIds,
        const omiBlkBitVect& mshChangedIds);

    void ComputeSetCutData();

private:
    double optionsTimestamp;// 1240, 155
};

#endif  // #ifdef gcuScene_h