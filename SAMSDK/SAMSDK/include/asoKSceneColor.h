/* -*- mode: c++ -*- */
#ifndef asoKSceneColor_h
#define asoKSceneColor_h

//
// Includes
//

// begin local includes

#include <bmeMesh.h>
#include <cowListString.h>
#include <omuVarrayPtr.h>
#include <sesCAttribColorMapCTX.h>
#include <smgSavedView.h>
#include <smgScene.h>
#include <smgSceneColor.h>
#include <smgTypes.h>
#include <typTypeTag.h>


// Forward declarations
class rgnKRegion;
class gdyCompositeHitSet;
class omuArguments;
class asoKScene;
class ftrPrimaryObject;
//
// Class definition
//

class asoKSceneColor : public smgSceneColor
{
public:

    asoKSceneColor();
    asoKSceneColor(asoKScene*);
    asoKSceneColor(asoKScene*, const asoKSceneColor& copy);
    ~asoKSceneColor();

    sesCAttribColorMapCTXTree* GetColorMappings() const;
    bool ModelExists() const;
    void GetNames(sesCAttribColorMapTypeEnm, cowListString&);
    void AllocateData(sesCAttribColorMapTypeEnm);
    void ProcessAttributeName(sesCAttribColorMapTypeEnm,
        int, int, int, const QString&);
    void ProcessUnassignedColor(int colorId);
    void ProcessLeafWithColor(omuArguments&, void*);
    void ProcessInstanceId(int instId, int colorId, float translucency = 1.0);
    void ProcessGeomInstanceId(int instId, int colorId, float translucency = 1.0);
    void ProcessMeshInstanceId(int instId, int colorId, float translucency = 1.0);
    void ProcessRegion(const gdyCompositeHitSet& hits, int colorId);
    void ProcessRegion(rgnKRegion& region, int colorId);
    void ClearColors();

    void ResetTranslucency();
    void ApplySurfTranslucency();
    void ApplyGeomTranslucency();

    virtual void SetInitialTranslucency(double translucency);
    virtual void SetGlobalTranslucency(bool tf);
private:
    asoKScene* _scene; // 192, 24
    cowMapInt2Int type2Atom; // 200
    void Init();
    bool IsMeshDisplayed(int instId);
    bool IsGeomDisplayed(int instId);

    const ftrPrimaryObject* GetPart(int instId) const;

    void SetColorCoding(bool onoff);
    bool _modifyColorSetting; // 224

    void UpdateDisplayTranslucency(double gTranslucency, double mTranslucency);
};

#endif  // #ifdef asoKSceneColor_h