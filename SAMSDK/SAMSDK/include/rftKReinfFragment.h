/* -*- mode: c++ -*- */
#ifndef rftKReinfFragment_h
#define rftKReinfFragment_h
///////////////////////////////////////////////////////////////////////////////
// File Name: rftKReinfFragment.h
// 
// Description:
//
//     The interface object of the region toolset.
//

//
// Begin Local Includes
//

#include <ftrPrimaryObjFragment.h>
#include <ftrPrimaryObjShortcut.h>
#include <cowListString.h>
#include <QString>
//
// Forward Declarations
//
class omuPrimitive;
class omuArguments;
class omuPrimTuple;

//
// Class definition
//

class rftKReinfFragment : public ftrPrimaryObjFragment
{
public:
    // Constructors, Destructor

    rftKReinfFragment();
    ~rftKReinfFragment();

    virtual omuPrimitive* Copy() const;

    omuPrimitive* GetSkins();
    omuPrimitive* GetStringers();
    omuPrimitive* Skin(omuArguments& args);
    omuPrimitive* Stringer(omuArguments& args);
    omuPrimitive* EditSkin(omuArguments& args);
    omuPrimitive* EditStringer(omuArguments& args);

    QString CommandPath(
        const QString&,
        const QString&,
        omuArguments&) const;
};
#endif  // #ifdef rftKReinfFragment_h