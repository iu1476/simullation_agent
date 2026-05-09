/* -*- mode: c++ -*- */
// gdyCompositeEditor.h
// A gdyCompositeEditor is created for displaying a set of brp_Body objects,
// and it carries the interface for displaying the brp_Body.
// It does this internally by maintaining a list of brp_PDOs, one per
// brp_Body.

#ifndef gdyCompositeEditor_h
#define gdyCompositeEditor_h

// Begin local includes

#include <gdyPageGeomEditor.h>

#include <omiIntTablePtr.h>
#include <omuVarrayPtr.h>
#include <omuVarrayInt.h>
#include <sesCPickGC.h>
#include <sesCDisplayOptions.h>
#include <gdyTypes.h>

class gdyCompositeHitSet;
class gdyPDO;

class gdyCompositeEditor : public gdyPageGeomEditor
{
public:
    // Constructor, destructor
    gdyCompositeEditor();
    ~gdyCompositeEditor();

    gdyPDO* GetPDO(uint instId) const;
    gdyPDO* GetPreviewPDO(uint instId) const;

    virtual void Unload();
    void UnloadInstancePdos(const omiBlkBitVect&);
    void PreviewUnload();

    void InvalidateDisplayLists(const omiBlkBitVect&);

    // Highlight stuff
    virtual void Draft(uint instId, gdrRenderer&) const {};
    virtual void Paint(uint instId, gdrRenderer&) const {};
    virtual void Highlight(uint instId, gdrRenderer&) const;
    virtual void PreviewHighlight(uint instId, gdrRenderer&) const;

    virtual void HighlightHits(const gdyCompositeHitSet* hitset, bool tf, uint level);

    virtual void ClearAllHighlights();
    virtual void ClearHighlights(int level = -1);


    virtual void UpdateDisplayOptions(const sesCDisplayOptions& g_o);
    const sesCDisplayOptions& DisplayOptions()const { return dispOptions; }

    virtual void SetPickGC(const sesCPickGC& gc);
    const sesCPickGC& PickGC()const { return pickGC; }

    uint NumSelections() const;
    void ClearSelections();

    void GetPageNums(omuVarrayInt* out) const;

    virtual gdyHitRecType HitRecType()const = 0;

    // Set and Get pickhitset
    void SetPickHitSet(gdyCompositeHitSet* hitset) { pickHitSet = hitset; }
    gdyCompositeHitSet* PickHitSet() { return pickHitSet; }
    const gdyCompositeHitSet* PickHitSet()const { return pickHitSet; }

    virtual void AppendHighlightedItems(gdyCompositeHitSet& selSet);

    virtual bool IsCompositeEditor() const;

protected:
    omiIntTablePtr pdos;             // 40, Contains a PDO for each page.
    omiIntTablePtr preview_pdos;   // 64, Contains a PDO for each page.
    sesCDisplayOptions dispOptions; // 88

    QString InstanceName(int instId) const;

private:

    void PrivateUnload(omiIntTablePtr& pdo_table);

    sesCPickGC pickGC; // 920

    // pointer to current referenced composite hitsets
    gdyCompositeHitSet* pickHitSet; // 1536, 192

};

#endif /* gdyCompositeEditor_h */