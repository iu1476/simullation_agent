/* -*- mode: c++ -*- */
#ifndef ptsKShellThicknessEditor_h
#define ptsKShellThicknessEditor_h

// Begin local includes

#include <gdyCompositeEditor.h>
#include <gdrRenderer.h>

class gdrASelector;
class dgpKScene;
class ptsKShellThicknessPDO;

class ptsKShellThicknessEditor : public gdyCompositeEditor
{
public:
    // Constructor, destructor
    ptsKShellThicknessEditor();
    ~ptsKShellThicknessEditor();

    gdyGeomEditor* Copy() const;
    const omuAtom& Type() const { return type_atom; }

    // Methods called from gdyEditor
    virtual void LoadPage(
        uint,
        const gdyDisplayRep& r,
        g3dSphere* extent_out
    );
    // Display interface
    virtual void Draft(uint pagenum, gdrRenderer&)const;
    virtual void Paint(uint pagenum, gdrRenderer&)const;
    virtual void PreviewDraftPage(uint pagenum, gdrRenderer&)const;
    virtual void PreviewPaintPage(uint pagenum, gdrRenderer&)const;
    virtual void ASelect(uint pagenum, gdrASelector&);

    virtual gdyHitRecType HitRecType()const;

private:

    ptsKShellThicknessEditor(const ptsKShellThicknessEditor& copy)
        :type_atom("ptsKShellThicknessEditor") {};

    ptsKShellThicknessPDO* CreatePDO(uint pagenum);
    omuAtom type_atom; // 1544
};

#endif /* ptsKShellThicknessEditor_h */