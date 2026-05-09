/* -*- mode: c++ -*- */
#ifndef sctKBeamProfileEditor_h
#define sctKBeamProfileEditor_h

// Begin local includes

#include <gdyPageGeomEditor.h>
#include <cowMapInt2Double.h>
#include <gruProfileData.h>
#include <dsrKBeamFeatureData.h>
#include <bmgBeamGlyph.h>
#include <sesCDisplayOptions.h>
#include <utlBtreeString2Int.h>
#include <omuVarrayPtr.h>

class ftrPrimaryObject;
class gdrASelector;
class dgpKScene;
class ptoKPart;
class omiBlkBitVect;

class sctKBeamProfileEditor : public gdyPageGeomEditor 
{
public:
    // Constructor, destructor
    sctKBeamProfileEditor();
    ~sctKBeamProfileEditor();

    gdyGeomEditor* Copy() const = 0;
    const omuAtom& Type() const = 0;

    // Methods called from gdyEditor
    virtual void LoadPage(
        uint,
        const gdyDisplayRep& r,
        g3dSphere* extent_out
    );
    virtual void Unload(void);
    virtual void UpdateDisplayOptions(const sesCDisplayOptions& dispOpts);
    virtual void ProcessDisplayOptions();

    // Display interface
    virtual void Draft(uint pagenum, gdrRenderer&) const;
    virtual void Paint(uint pagenum, gdrRenderer&) const;
    virtual void PreviewDraftPage(uint pagenum, gdrRenderer&) const;
    virtual void PreviewPaintPage(uint pagenum, gdrRenderer&) const;
    virtual void ASelect(uint pagenum, gdrASelector&);

    virtual const ftrPrimaryObject* OriginalPart(
        const ftrPrimaryObject*, uint instId) const = 0;

protected:

    bool showBeamProfiles; // 40

    void CreateBeamProfiles(bool forceCreation = false);
    void CreateBeamProfiles(const gdyDisplayRep& rep,
        uint instId, bool forceCreation = false);

    void ComputeBBox();

    void SetInstanceTS(int instId);
    double GetInstanceTS(int instId) const;
    void ResetAllTS();
    void GetDisplayedEntities(int instId, const omiBlkBitVect*&) const;
    void CreateGruBeamData();
    void ClearData();
    void SetBeamScaleFactor(float scale);

    cowMapInt2Double instanceTSMap; // 48

    // New data structures based on the new design
    utlBtreeString2Int m_profileMap; // 72
    omuVarrayPtr m_beamProfiles; // 88
    dsrKMapId2BeamFeatureDataP m_instId2BeamDataP; // 120
    bmgBeamGlyph m_beamGlyph; // 144
    float m_beamScaleFactor; // 200, 50

    sesCDisplayOptions m_dispOptions; // 208
private:
    sctKBeamProfileEditor(const sctKBeamProfileEditor& copy) {}

};

#endif /* sctKBeamProfileEditor_h */