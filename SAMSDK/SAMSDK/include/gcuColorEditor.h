/* -*- mode: c++ -*- */
#ifndef gcuColorEditor_h
#define gcuColorEditor_h

// Begin local includes

#include <gdyNonPageGeomEditor.h>

class brpDisplayEditor;
class gdrASelector;

class gcuColorEditor : public gdyNonPageGeomEditor 
{
public:
    // Constructor, destructor
    gcuColorEditor();
    ~gcuColorEditor();

    //To use the GeomEditor registration mechanism
    gcuColorEditor(const gcuColorEditor&);
    gdyGeomEditor* Copy() const;

    // Type access
    const omuAtom& Type() const { return type_atom; }

    // Methods called from gdyEditor
    virtual void Load(const gdyDisplayRep* r,
        g3dSphere* extent_out);
    virtual void Unload(void);
    virtual void UpdateDisplayOptions(const sesCDisplayOptions& dispOpts);
    virtual void ProcessDisplayOptions();
    virtual void ProcessSetChanges();
    virtual void ColorCodeRegions(bool globalTranslucency = false) const;

    // Display interface
    virtual void Draft(gdrRenderer&) const;
    virtual void Paint(gdrRenderer&) const;
    virtual void ASelect(gdrASelector&) const;

private:

    // Type Information
    omuAtom type_atom; // 40
};

#endif /* gcuColorEditor_h */