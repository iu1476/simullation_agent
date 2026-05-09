/* -*- mode: c++ -*- */
#ifndef kbcKBCEditor_h
#define kbcKBCEditor_h

// Includes
// Begin local includes
#include <gdyNonPageGeomEditor.h>
#include <cowListString.h>
#include <omuAtom.h>
#include <gruSymbolListMap.h>
#include <sesCDisplayOptions.h>

// Forward declarations
class asoKScene;
class g3dSphere;
class gdrASelector;
class gdrRenderer;
class kbcCBC;

// Class definition
class kbcKBCEditor : public gdyNonPageGeomEditor
{
public:
    kbcKBCEditor();
    virtual ~kbcKBCEditor();

    virtual gdyGeomEditor* Copy() const;

    // Type access
    const omuAtom& Type() const { return type_atom; }

    // Methods called from gdyEditor
    void Load(const gdyDisplayRep* r, g3dSphere*);

    // Display interface
    void Draft(gdrRenderer&) const;
    void Paint(gdrRenderer&) const;
    void ASelect(gdrASelector&) const;

    // Update display options.
    void UpdateDisplayOptions(const sesCDisplayOptions&);
    virtual void Highlight(gdrRenderer&) const;

    //Set highlighted BC
    virtual void SetHighlightedBC(const QString& bcName);
    void HighlightBC(const QString& bcName);
    void UnhighlightBC(const QString& bcName);
    void UnhighlightAll();

private:
    void RebuildSymbolListMap();
    void ClearSymbolListMap() { symbolListMap.Clear(); MarkStale(); }
    void MarkStale() { staleSymbolListMap = true; }
    void MarkFresh() { staleSymbolListMap = false; }
    bool IsStale() { return staleSymbolListMap; }
    void SetTimeStamp(double ts) { timeStamp = ts; }

    QString stepName; // 40, 5; 48, 6
    bool showBCs; // 56
    bool staleSymbolListMap; // 57
    cowListString highlightedBCs; // 64
    gruSymbolListMap symbolListMap; // 96
    cowListString otherDeltas; // 144
    double timeStamp; // 176, 22
    omuAtom type_atom; // 184

    // display options data
    sesCDisplayOptions localDisplayOptions; // 192
};

#endif