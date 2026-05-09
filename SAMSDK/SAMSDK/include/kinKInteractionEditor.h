/* -*- mode: c++ -*- */
#ifndef kinKInteractionEditor_h
#define kinKInteractionEditor_h


//
// Includes
//

// Begin local includes

#include <gdyNonPageGeomEditor.h>

#include <cowListString.h>
#include <gruListSymbolCOW.h>
#include <omuAtom.h>
#include <omiBtree.h>
#include <gruSymbolListMap.h>
#include <sesCDisplayOptions.h>

//
// Forward declarations
//

class asoKScene;
class g3dSphere;
class gdrASelector;
class gdrRenderer;
class gdyDisplayRep;
class kinCInteraction;

//
// Class definition
//

class kinKInteractionEditor : public gdyNonPageGeomEditor
{
public:
    kinKInteractionEditor();
    ~kinKInteractionEditor();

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

    //Set highlighted interaction
    void SetHighlightedInteraction(const QString& intName);
    void HighlightInteraction(const QString& intName);
    void UnhighlightAll();

private:
    void RebuildSymbolListMap();
    void ClearSymbolListMap() { symbolListMap.Clear(); MarkStale(); }
    void MarkStale() { staleSymbolListMap = true; }
    void MarkFresh() { staleSymbolListMap = false; }
    bool IsStale() { return staleSymbolListMap; }
    void SetTimeStamp(double ts) { timeStamp = ts; }

    QString stepName; // 40, 5; 48, 6
    bool showInteractions; // 56
    bool staleSymbolListMap; // 144
    cowListString highlightedInteractions; // 64

    gruSymbolListMap symbolListMap; // 96
    double timeStamp; // 152, 19
    omuAtom type_atom; // 160

    // display options data
    sesCDisplayOptions localDisplayOptions; // 168
};


#endif