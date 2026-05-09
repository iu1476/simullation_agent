/* -*- mode: c++ -*- */
#ifndef sctKPartBeamProfileEditor_h
#define sctKPartBeamProfileEditor_h

// Begin local includes

#include <sctKBeamProfileEditor.h>

class sctKPartBeamProfileEditor : public sctKBeamProfileEditor
{
public:
    // Constructor, destructor
    sctKPartBeamProfileEditor();
    ~sctKPartBeamProfileEditor();

    //To use the GeomEditor registration mechanism
    gdyGeomEditor* Copy() const;

    // Type access
    const omuAtom& Type() const { return type_atom; }

    // Methods called from gdy_Editor
    virtual void ProcessSetChanges();

    virtual const ftrPrimaryObject* OriginalPart(const ftrPrimaryObject*, uint instId) const;

private:
    sctKPartBeamProfileEditor(const sctKPartBeamProfileEditor& copy)
        :   type_atom("sctKPartBeamProfileEditor") { }

    omuAtom type_atom;
};

#endif /* sctKPartBeamProfileEditor_h */