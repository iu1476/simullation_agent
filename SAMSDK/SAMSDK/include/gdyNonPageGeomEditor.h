#ifndef gdyNonPageGeomEditor_h
#define gdyNonPageGeomEditor_h

// Begin local includes

#include <omuVarrayInt.h>
#include <omuAtom.h>
#include <gdyGeomEditor.h>

// End local includes

class gdyDisplayRep;


class gdyNonPageGeomEditor : public gdyGeomEditor
{
public:
    // Constructor, virtual destructor
    gdyNonPageGeomEditor();
    virtual ~gdyNonPageGeomEditor();

    // Type access
    virtual const omuAtom& Type() const = 0;

    // Type
    virtual bool IsPageGeomEditor() const;

    // Methods called from gdyEditor
    virtual void Load(const gdyDisplayRep* r, g3dSphere*);
    virtual void Unload(void);

    // Display interface
    virtual void Sketch(gdrRenderer&) const;
    virtual void Draft(gdrRenderer&) const = 0;
    virtual void Paint(gdrRenderer&) const = 0;
    virtual void ASelect(gdrASelector&) const = 0;
    virtual void DSelect(gdrASelector&) const;

    // Display interface: displaying highlights.
    // This call comes after the regular display calls for all
    // the pages for all the editors are completed.
    // Caller must make sure that depth buffering is
    // already off.
    // 
    // This ensures that highlights are always visible.
    // 
    virtual void Highlight(gdrRenderer&) const;
};

#endif /* gdyNonPageGeomEditor_h */