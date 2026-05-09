/* -*- mode: c++ -*- */
#ifndef smgSceneColor_h
#define smgSceneColor_h

//
// Includes
//

// begin local includes

#include <cowListInt.h>
#include <cowListString.h>
#include <cowMapInt2Int.h>
#include <QString>
#include <sesCAttribColorMapCTX.h>
#include <smgSavedView.h>
#include <smgScene.h>
#include <smgTypes.h>
#include <typTypeTag.h>

//
// Class definition
//
class omuArguments;


class smgSceneColor
{
public:

    smgSceneColor();
    smgSceneColor(smgScene*);
    smgSceneColor(smgScene*, const smgSceneColor& copy);
    virtual ~smgSceneColor();

    sesCAttribColorMapCTX* GetAttribColorMapCTX(const QString mapName);
    const sesCColorModeEnm SesColorMode() const { return sesColorMode; }
    cowListString GetAttribColorMapKeys() const
    {
        return kwdTypes;
    }
    int NumAttribColorMaps() const
    {
        return kwdTypes.Length();
    }

    static void ColorMapCB(void* obj, const sesCAttribColorMapCTX* ctx);
    void UpdateAvgRgnMap();

    virtual sesCAttribColorMapCTXTree* GetColorMappings() const = 0;
    virtual bool ModelExists()const { return false; }
    virtual void GetNames(sesCAttribColorMapTypeEnm, cowListString&)
    {
        return;
    }
    virtual void ProcessAttributeName(sesCAttribColorMapTypeEnm,
        int, int, int, const QString&)
    {
        return;
    }
    virtual void ProcessUnassignedColor(int colorId)
    {
        return;
    }
    virtual void ProcessLeafWithColor(omuArguments&, void*)
    {
        return;
    }
    virtual void AllocateElem(bool = false)
    {
        return;
    }
    virtual void AllocateData(sesCAttribColorMapTypeEnm)
    {
        return;
    }
    // WARNING: Do not modifyModes unless you are absolutely certain about
    // what you are doing
    virtual void UpdateAttributeColors(const sesCAttribColorMapCTX* ctx, bool modifyModes = false);
    virtual void ClearColors();
    int* GetColorMapColors(const sesCAttribColorMapCTX* ctx);
    void SetUnassignedColorId(int colorId) { unassignedItemColorId = colorId; }
    void SetUnassignedColor(const QString& col) { unassignedItemColor = col; }
    int UnassignedColorId() { return unassignedItemColorId; }
    const QString& UnassignedColor() { return unassignedItemColor; }
    void SetAppendMode(bool append);
    void GetActiveColorModes(cowListInt&);
    void GetAttributeMapsColorsKwds(cowListInt& ctx_types,
        cowListInt& ctx_colors,
        cowListString& kwd_types);
    double GetTranslucency() { return initialTranslucency; }
    virtual void SetInitialTranslucency(double translucency);

    bool HasGlobalTranslucency() { return globalTranslucency; }
    virtual void SetGlobalTranslucency(bool tf);

    bool CmdIssued() { return cmdIssued; }
    void ResetCmdIssued() { cmdIssued = false; }

    // Methods for procedure translucency support
    virtual void ResetTranslucency() {}
    virtual void ApplySurfTranslucency() {};
    virtual void ApplyGeomTranslucency() {};

    virtual void SetColorUpdates(bool tf)
    {
        disableUpdates = !tf;
    }

    bool UpdateColors()
    {
        return !disableUpdates;
    }

	void AddMapSupport(int ctxType, int ctxColor, const QString& keyword);

protected:
    smgScene* _scene; // 8, 1
    sesCColorModeEnm  sesColorMode; // 16, 4
    int unassignedItemColorId; // 20, 5
    QString unassignedItemColor; // 24, 3; 32, 4 
    cowListInt activeColorModes; // 40
    bool appendAttrib; // 72
    bool disableUpdates; // 73

    cowListInt ctxTypes; // 80
    cowListInt ctxColors; // 112
    cowListString kwdTypes; // 144
    double initialTranslucency; // 176, 22
    bool globalTranslucency; // 184
    bool cmdIssued; // 185
    void Init();
};


#endif  // #ifdef smgSceneColor_h
