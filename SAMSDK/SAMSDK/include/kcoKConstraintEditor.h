/* -*- mode: c++ -*- */
#ifndef kcoKConstraintEditor_h
#define kcoKConstraintEditor_h

//
// Includes
//

// Begin local includes

#include <gdyNonPageGeomEditor.h>
#include <gruListSymbolCOW.h>
#include <kcoCConstraint.h>
#include <omuAtom.h>
#include <omiBtree.h>
#include <gruSymbolListMap.h>
#include <sesCDisplayOptions.h>
#include <cowListString.h>

//
// Forward declarations
//

class asoKScene;
class g3dSphere;
class gdrASelector;
class gdrRenderer;
class gdyDisplayRep;
class kcoCConstraint;
class omuAtom;

//
// Class definition
//

class kcoKConstraintEditor : public gdyNonPageGeomEditor
{
public:
    kcoKConstraintEditor();
    ~kcoKConstraintEditor();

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

    //Set highlighted constraint
    void SetHighlightedConstraint(const QString& constraintName);
    void HighlightConstraint(const QString& constraintName);
    void UnhighlightAll();

private:
    void RebuildSymbolListMap();
    void ClearSymbolListMap() { symbolListMap.Clear(); MarkStale(); }
    void MarkStale() { staleSymbolListMap = true; }
    void MarkFresh() { staleSymbolListMap = false; }
    bool IsStale() { return staleSymbolListMap; }
    void SetTimeStamp(double ts) { timeStamp = ts; }

    bool showConstraints; // 40
    bool staleSymbolListMap; // 128

    cowListString highlightedConstraints; // 48

    gruSymbolListMap symbolListMap; // 80
    double timeStamp; // 136, 17
    omuAtom type_atom; // 144, 18

    // display options data
    sesCDisplayOptions localDisplayOptions; // 152
};

#endif