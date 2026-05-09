/* -*- mode: c++ -*- */

#ifndef refRefPointPDO_h
#define refRefPointPDO_h

// Begin local includes

#include <g3dSphere.h>
#include <QString>
#include <cowMapInt2ListInt.h>
#include <sesCDisplayOptions.h>
#include <sesCPickGC.h>
#include <omuVarrayPtr.h>
#include <gdyPDO.h>
#include <gslBBox.h>

class gdrRenderer;
class gdrASelector;
class brpRefHitRecord;
class brpBody;
class brpDisplayGeom;
class gslPoint;
class refRefPointEditor;
class gdyCompositeHit;
class gdySingleCompHit;

class refRefPointPDO : public gdyPDO
{
public:

    // Constructor, Destructor
    refRefPointPDO(
        const brpDisplayGeom*,
        const refRefPointEditor*
    );
    ~refRefPointPDO();

    const brpRefHitRecord& GetSelection(uint idx) const
    {
        return *(const brpRefHitRecord*)selections[idx];
    }
    void AddSelection(uint datum_id, float depth);
    int NumSelections() const { return selections.Length(); }
    void ClearSelections();

    void SetPickFeature(bool tf);

    ///////////////////////////////////////////////////////////////////
    // Access to highlighted entity list.

    virtual void HighlightCompHit(
        const gdyCompositeHit& compHit,
        bool tf,
        int level = 1
    );
    void Highlight(int featId, bool tf, int level = 1);
    void HighlightAll(bool tf = true, int highlightLevel = 1);
    virtual void ClearHighlights(int highlightLevel);

    ///////////////////////////////////////////////////////////////////
    // Standard drawing routine:  takes into account
    // the currently highlighted entities to draw them in the
    // highlight color.  Uses the display flags.

    void DraftWithoutDepth(gdrRenderer&) const;
    void DrawHighlights(gdrRenderer&);

    gslBBox BBox(void) const;

    // Standard picking routine: 
    // Uses the pick flags, and returns a list of component ids.
    // Don't use the third arg if you already know the type.

    void Pick(gdrASelector&);

    ///////////////////////////////////////////////////////////////////
    // Access to the datum

    // Draw a single datum (used by Hit class during de-select)
    void DrawRefPoint(gdrASelector& as, uint featId) const;

    const cowListInt& FeatureIds()const { return featIds; }
    virtual QString GetEntityName(const gdySingleCompHit& hit)const;
    QString GetDisplayName(uint featId) const;
    void SetIsPreview() { isPreview = true; }

    void CollectHighlightedItems(gdyCompositeHitSet& selSet);

    static bool VerifyAndAddCompHit(const gdyCompositeHit* comp, sesCPickGC* gc);

    const brpBody* GetBody() { return body; }


private:

    int instId; // 24, 6
    const brpBody* body; // 32, 4

    cowListInt featIds; // 40 feature ids of ref points

    // map of highlight level to  ids of highlighted datums
    cowMapInt2ListInt highlights; // 72

    uint pickfilter; // 96, 24
    bool isPreview; // 100

    // Selections
    omuVarrayPtr selections;  // 104 brpRefHitRecord*

    void Draw(gdrRenderer&, const cowListInt&) const;

    void RenderRefPoint(
        gdrRenderer& renderer,
        const gslPoint& pnt,
        const QString& name
    )const;

    const refRefPointEditor* refPtEditor; // 136, 17
};

#endif /* refRefPointPDO_h */