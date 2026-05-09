/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: sctKAssyBeamProfileEditor.h
// 
// Description:
//
//

#ifndef sctKAssyBeamProfileEditor_h
#define sctKAssyBeamProfileEditor_h

// Begin local includes

#include <sctKBeamProfileEditor.h>

class sctKAssyBeamProfileEditor : public sctKBeamProfileEditor 
{
public:
    // Constructor, destructor
    sctKAssyBeamProfileEditor();
    ~sctKAssyBeamProfileEditor();

    //To use the GeomEditor registration mechanism
    gdyGeomEditor * Copy() const;

    // Type access
    const omuAtom& Type() const { return type_atom; }

    virtual void ProcessSetChanges();

    virtual const ftrPrimaryObject* OriginalPart(
	const ftrPrimaryObject*, uint instId) const;

private:
    sctKAssyBeamProfileEditor( const sctKAssyBeamProfileEditor &copy )
    : type_atom("sctKAssyBeamProfileEditor"){}

    omuAtom type_atom;

};

#endif /* sctKAssyBeamProfileEditor_h */


