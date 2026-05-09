/* -*- mode: c++ -*- */
#ifndef ptsKSceneColor_h
#define ptsKSceneColor_h

//
// Includes
//

// begin local includes

#include <cowListString.h>
#include <QString>
#include <sesCAttribColorMapCTX.h>
#include <smgSavedView.h>
#include <smgSceneColor.h>
#include <smgTypes.h>
#include <typTypeTag.h>


// Forward declarations
class rgnKRegion;
class gdyCompositeHitSet;
class omuArguments;
class ptsKScene;

//
// Class definition
//

class ptsKSceneColor : public smgSceneColor
{
public:

    ptsKSceneColor();
    ptsKSceneColor(ptsKScene*);
    ptsKSceneColor(ptsKScene*, const ptsKSceneColor& copy);
    virtual ~ptsKSceneColor();

    sesCAttribColorMapCTXTree* GetColorMappings() const;
    bool ModelExists() const;
    void GetNames(sesCAttribColorMapTypeEnm, cowListString&);
    void ProcessAttributeName(sesCAttribColorMapTypeEnm,
        int, int, int, const QString&);
    void AllocateData(sesCAttribColorMapTypeEnm);
    void ProcessUnassignedColor(int colorId);
    void ProcessInstanceId(int instId, int colorId, double translucency = 1.0);
    void ProcessGeomInstanceId(int instId, int colorId, double translucency = 1.0);
    void ProcessMeshInstanceId(int isntId, int colorId, double translucency = 1.0);
    void ProcessLeafWithColor(omuArguments&, void*);
    void ProcessRegion(const gdyCompositeHitSet& hits, int colorId);
    void ProcessRegion(rgnKRegion& region, int colorId);
    void ProcessGeomRegion(rgnKRegion& region, g3dColor& color);
    void ProcessMeshRegion(rgnKRegion& region, g3dColor& color);
    void ClearColors();

    void ResetTranslucency();
    void ApplySurfTranslucency();
    void ApplyGeomTranslucency();

    virtual void SetInitialTranslucency(double translucency);
    virtual void SetGlobalTranslucency(bool tf);

	void InsertTypeAtomMapping(int type, const QString& atomName);

private:
    ptsKScene* _scene; // 192, 24
    void Init();
    cowMapInt2Int type2Atom; // 200
    bool IsMeshDisplayed();
    bool IsGeomDisplayed();

    void SetColorCoding(bool onoff);
    bool _modifyColorSetting; // 224

    void UpdateDisplayTranslucency(double gTranslucency, double mTranslucency);
};

#endif  // #ifdef ptsKSceneColor_h