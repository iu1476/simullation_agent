/* -*- mode: c++ -*- */
#ifndef skcSketchEditor_h
#define skcSketchEditor_h

//
// Begin local includes
//
#include <gdyNonPageGeomEditor.h>
#include <omuAtom.h>

//
// Forward Declarations
//

class gdrASelector;
class skcPDO;

class skcSketchEditor : public gdyNonPageGeomEditor
{
public:
    // Constructor, destructor
    skcSketchEditor();
    virtual ~skcSketchEditor();

    skcPDO* GetPDO() { return _sketchPdo; }
    void SetPDO(skcPDO* pdo);

    // required?
    virtual const omuAtom& Type() const;
    virtual void Draft(gdrRenderer&) const;
    virtual void Paint(gdrRenderer&) const;
    virtual void ASelect(gdrASelector&) const;

private:
    skcPDO* _sketchPdo; // 40, 5
    omuAtom type_atom; // 48
};

#endif /* skcSketchEditor_h */