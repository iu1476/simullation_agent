/* -*- mode: c++ -*- */
#ifndef dgpKScene_h
#define dgpKScene_h

//
// Includes
//

// begin local includes

#include <gcuScene.h>
#include <omuPrimType.h>
#include <gslBBox.h>
#include <expEnums.h>
#include <utlBtreeInt2Int.h>

//
// Forward declarations
//
class dgpKDisplayGroupInstanceCat;
class dgpKDisplayGroupInstance;
class dgbKDisplayGroup;
class g3dBoundingVolume;
class dgpKLeafState;
class gdyCompositeHitSet;

//
// Class declaration
//

class dgpKScene : public gcuScene
{
public:
    dgpKScene(int vp, omuObjectToDisplayTypeEnm type);
    dgpKScene(int vp, const QString& layerName, const dgpKScene&);
    ~dgpKScene();

    dgpKDisplayGroupInstanceCat* ActiveDgCat() const { return activeDgCat; }
    const dgpKDisplayGroupInstanceCat* ConstActiveDgCat() const { return activeDgCat; }
    void SetDisplayGroup(omuPrimTuple& dgs);

    // highlighting dgs
    void HighlightDGs(const cowListString&, expDgTypeEnm, bool tf = true);

    void ObtainItemsFromDGs(const cowListString&,
        expDgTypeEnm enm,
        gdyCompositeHitSet& hitSet);

    ///////////////////////////
    // Display Group Operations
    void DGChanged();
    void DGDeleted();

    void ComputeModelBBox();  // stores the model_bbox here
    gslBBox ComputeGeomBBox()const;

    const gslBBox& GetModelBBox()const { return model_bbox; }
    dgbKDisplayGroup* InitializeDG();
    g3dSphere ComputeExtent()const;

    // This method sets the bouding volume passed in with
    // a set of vertexes in world coordinates that define
    // a bounding box enclosing the model
    // 
    void GetBoundingVolumeWorldCoords(g3dBoundingVolume* pBoundingVolume) const;

    virtual double GetDGTimeStamp() const;
    // Computes the instance dg time stamp, overall dg time stamp
    virtual void CalculateDGTimeStamp(utlBtreeInt2Int& instDGMap, uint& dgTS) const;

    // pick step used during rotation about a point
    virtual modCPickStep* getPickPointStep(int seq);
    virtual modCPickStep* getPickStep(const sesCPickGC& args, int seq);

    gslBBox& TransientBBox() { return transient_bbox; }

    void SetBeamBBox(gslBBox& beamBbox)
    {
        beam_bbox.SetLowHigh(beamBbox.Low(), beamBbox.High());
    }

    void SetShellBBox(gslBBox& shellBbox)
    {
        shell_bbox.SetLowHigh(shellBbox.Low(), shellBbox.High());
    }
protected:
    void InitDisplayGroup();
    void CreateDefaultDG(bool processDg);

    void UpdateDgFromDisplayRep(dgpKDisplayGroupInstance*);

    virtual void UpdateSceneDisplay() = 0;
    virtual void FireQuery() = 0;

    QString GetDGName(int suffix) const;

    dgpKDisplayGroupInstance* GetDGInstance();
    const dgpKDisplayGroupInstance* GetDGInstance()const;

    void ComputeModelBBox(const gslBBox& geometry_bbox);
    void UpdateDatumOutlines(const gslBBox& geometry_bbox);

    // used by display groups to prevent unnecessary refreshes
    bool  _dgRefresh; // 1248

    gslBBox model_bbox;   // full model - includes datums and ref pts, 1256, 157
    gslBBox beam_bbox;    // bounding box for beam profiles, 1352, 169
    gslBBox shell_bbox;    // bounding box for shell thickness, 1448, 181

    // bbox of anything temporary that may get displayed during a
    // procedure
    gslBBox transient_bbox; // 1544, 193

protected:

    virtual void AddInstanceLeaf(dgbKDisplayGroup*,
        const dgpKDisplayGroupInstance*,
        const ftrPrimaryObjShortcut&);

private:

    omuObjectToDisplayTypeEnm _scnType; // 1640

    dgpKDisplayGroupInstanceCat* activeDgCat; // 1648, 206

    void ReloadNonPageGeomEditors();
    void AddNewLeafsToDgTree(const dgpKDisplayGroupInstance*);
    void AddDatumLeaf(dgbKDisplayGroup*,
        const dgpKLeafState*,
        const ftrPrimaryObjShortcut&,
        uint);
    void AddRefPtLeaf(dgbKDisplayGroup*,
        const dgpKLeafState*,
        const ftrPrimaryObjShortcut&,
        uint);
    void AddGeomLeaf(dgbKDisplayGroup*,
        const dgpKLeafState*,
        const ftrPrimaryObjShortcut&,
        uint);

    //////////////////
    // Hidden
    dgpKScene(const dgpKScene&);
    dgpKScene& operator=(const dgpKScene&);
    int operator==(const dgpKScene&) const;
    int operator!=(const dgpKScene&) const;
};

#endif  // #ifdef dgpKScene_h
