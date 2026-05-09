/* -*- mode: c++ -*- */
#ifndef kefKInertiaEditor_h
#define kefKInertiaEditor_h

//
// Begin local includes
//
#include <gdyNonPageGeomEditor.h>
#include <gruSymbolListMap.h>
#include <sesCDisplayOptions.h>
#include <cowListString.h>

//
// Forward Declarations
//
class ftrPrimaryObject;
class gslMatrix;


class kefKInertiaEditor : public gdyNonPageGeomEditor
{
public:
    // Constructor, destructor
    kefKInertiaEditor();
    virtual ~kefKInertiaEditor();

    virtual gdyGeomEditor* Copy() const;

    // Type access
    const omuAtom& Type() const { return type_atom; }

    // Methods called from gdyEditor
    virtual void Load(const gdyDisplayRep* r, g3dSphere*);
    virtual void Unload();
    virtual void Draft(gdrRenderer&) const;
    virtual void Paint(gdrRenderer&) const;
    virtual void ASelect(gdrASelector&) const;
    virtual void Highlight(gdrRenderer&) const;


    void SetHighlightedInertia(const QString&);
    void HighlightInertia(const QString& inertiaName);
    void UnhighlightAll();
    void UpdateDisplayOptions(const sesCDisplayOptions&);

private:
    void RebuildSymbolListMap();

    void ClearSymbolListMap() { symbolListMap.Clear(); MarkStale(); }
    void MarkStale() { staleSymbolListMap = true; }
    void MarkFresh() { staleSymbolListMap = false; }
    bool IsStale() { return staleSymbolListMap; }
    void SetTimeStamp(double ts) { timeStamp = ts; }

    void Draw(gdrRenderer& drafter, bool paintMode) const;
    void CreateSymbols(bool repopulate, const ftrPrimaryObject* po,
        const QString& instanceName, const gslMatrix& transform);

    bool showEOs; // 40
    bool staleSymbolListMap; // 128
    cowListString highlightedInertias; // 48

    gruSymbolListMap symbolListMap; // 80
    double timeStamp; // 136, 17
    omuAtom type_atom; // 144

    // display options data
    sesCDisplayOptions localDisplayOptions; // 152

};

#endif /* kefKInertiaEditor_h */