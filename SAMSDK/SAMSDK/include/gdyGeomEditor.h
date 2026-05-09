#ifndef gdyGeomEditor_h
#define gdyGeomEditor_h

// Begin local includes

#include <QString>
#include <cowArrayCOW.h>

#include <omuVarrayInt.h>
#include <omuTableInt.h>
#include <omuAtom.h>

class g3dColor;
class g3dPoint;
class g3dSphere;

class gdrASelector;
class gdrRenderer;

class gdyEditor;

class sesCDisplayOptions;
class gdyCompositeHitSet;

class gdyGeomEditor
{
public:
    // Constructor, virtual destructor
    gdyGeomEditor();
    virtual ~gdyGeomEditor();

    // Type access
    virtual const omuAtom& Type() const = 0;

    // Methods called from gdyEditor
    virtual void Unload(void) = 0;

    // Type
    virtual bool IsPageGeomEditor() const;

    // Access to gdyEditor
    void SetEditor(gdyEditor* e) { editor = e; }
    const gdyEditor* GetEditor(void) const { return editor; }
    gdyEditor* GetMutableEditor(void) { return editor; }

    virtual void ProcessDisplayOptions() {} // do nothing by default
    virtual void ProcessSetChanges() {} // do nothing by default

    virtual void VolatileDraft(omuVarrayInt& regular_pages,
        omuTableInt& display_flags,
        gdrRenderer& renderer) const {};

    virtual void VolatilePaint(omuVarrayInt& regular_pages,
        omuTableInt& display_flags,
        gdrRenderer& renderer) const {};

    virtual void PreviewDraft(omuVarrayInt& preview_pages,
        gdrRenderer& renderer) const {};

    virtual void PreviewPaint(omuVarrayInt& preview_pages,
        gdrRenderer& renderer) const {};

    // Update display options.
    virtual void UpdateDisplayOptions(const sesCDisplayOptions& d_o);

    void DisplayText(gdrRenderer&, const g3dPoint& p) const;
    void DisableDisplayText(void) { display_text = false; }

    virtual gdyGeomEditor* Copy() const;

    virtual void ClearAllHighlights();

    virtual void AppendHighlightedItems(gdyCompositeHitSet& selSet) {} // no-op

    // Only implemented by annK_AnnotationEditor
    virtual void DrawAnnotations(gdrRenderer&) const;


protected:

    // Display text during ambiguious selection (called by _Hit classes)
    bool display_text; // 8
    int display_id; // 12, 3
    QString disp_string; // 16, 2; 24, 3
    void SetDisplayTextData(int id, const QString& str, bool tf = true);

private:
    gdyEditor* editor; // 32, 4

};

// A virtual COW for use where a gdyGeomEditor needs to be held by value
COWARRAYCOW2_DECL(gdyGeomEditor, cowVirtual);

#endif /* gdyGeomEditor_h */