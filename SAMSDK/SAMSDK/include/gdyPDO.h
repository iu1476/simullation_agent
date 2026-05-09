/* -*- mode: c++ -*- */
#ifndef gdyPDO_h
#define gdyPDO_h

// Begin local includes

#include <QString>
#include <gdrRenderer.h>
#include <sesCDisplayOptions.h>
#include <sesCPickGC.h>

class g3dColor;
class gdyCompositeHit;
class gdySingleCompHit;
class gdyCompositeHitSet;
class gdyCompositeEditor;
class smgScene;

class gdyPDO
{
public:

    // Constructor, Destructor
    gdyPDO();
    gdyPDO(const gdyCompositeEditor* editor);
    virtual ~gdyPDO();

    void SetEditor(const gdyCompositeEditor* editor) { _pEditor = editor; }

    const sesCDisplayOptions& DisplayOptions()const;

    const sesCPickGC& PickGC() const;
    sesCPickGC& PickGC();

    virtual QString GetEntityName(const gdySingleCompHit& hit) const;

    ///////////////////////////////////////////////////////////////////
    // Access to highlighted entity list.
    virtual void HighlightCompHit(const gdyCompositeHit& compHit, bool tf, int highlightLevel) {};

    virtual void ClearHighlights(int highlightLevel) {};

    virtual void DrawHighlights(gdrRenderer& r) = 0;

    virtual void CollectHighlightedItems(gdyCompositeHitSet& selSet) {}

    virtual void InvalidateDisplayLists() {}


protected:
    const gdyCompositeEditor* _pEditor; // 8, 1
    virtual smgScene* GetScene()const { return 0; }

    void EnableCut(gdrRenderer&,
        bool autoDetect = true,
        bool clip = false,
        bool cap = false) const;
    // The passed in cap color will be used only if 
    // display options does not store a valid color
    void DisableCut(gdrRenderer&, const g3dColor* capColor = NULL) const;
    void PauseClipCaps(gdrRenderer&)const;
    void ResumeClipCaps(gdrRenderer&)const;

    bool ExecuteDL(gdrRenderer&, gdrDLId&, int instId);
    bool DisableDL(gdrRenderer&);

    uint DisplayTS(int instId) const;

    bool _clipEnabled; // 16
    bool _capEnabled; // 17
};

#endif /* gdyPDO_h */