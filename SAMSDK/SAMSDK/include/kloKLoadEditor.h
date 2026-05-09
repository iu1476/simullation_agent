/* -*- mode: c++ -*- */
#ifndef kloKLoadEditor_h
#define kloKLoadEditor_h


//
// Includes
//

// Begin local includes

#include <gdyNonPageGeomEditor.h>
#include <cowListString.h>
#include <omuAtom.h>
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
class kloCLoad;



//
// Class definition
//

class kloKLoadEditor : public gdyNonPageGeomEditor
{
public:
    kloKLoadEditor();
    ~kloKLoadEditor();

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

    //Set highlighted load
    void SetHighlightedLoad(const QString& loadName);
    void HighlightLoad(const QString& loadName);
    void UnhighlightLoad(const QString& loadName);
    void UnhighlightAll();

private:
    void RebuildSymbolListMap();
    void ClearSymbolListMap() { symbolListMap.Clear(); MarkStale(); }
    void MarkStale() { staleSymbolListMap = true; }
    void MarkFresh() { staleSymbolListMap = false; }
    bool IsStale() { return staleSymbolListMap; }
    void SetTimeStamp(double ts) { timeStamp = ts; }

    QString stepName; // 40, 5; 48, 6
    bool showLoads; // 56
    cowListString highlightedLoads; // 64

    gruSymbolListMap symbolListMap; // 96
    bool staleSymbolListMap; // 144
    cowListString otherDeltas; // 152
    double timeStamp; // 184, 23
    omuAtom type_atom; // 192

    // display options data
    sesCDisplayOptions localDisplayOptions; // 200
};

#endif