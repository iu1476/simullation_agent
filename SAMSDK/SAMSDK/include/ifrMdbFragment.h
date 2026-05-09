/* -*- mode: c++ -*- */
#ifndef ifrMdbFragment_h
#define ifrMdbFragment_h

// Begin Local Includes

#include <basMdbFragment.h>

// Forward Declarations

class omuArguments;

// Class definition

class ifrMdbFragment : public basMdbFragment
{
public:

    ifrMdbFragment();
    ifrMdbFragment(const ifrMdbFragment&);
    virtual ~ifrMdbFragment();

    omuPrimitive* Copy() const;

    omuPrimitive* ModelFromOdbFile(omuArguments&) const;
    omuPrimitive* ModelFromInputFile(omuArguments&) const;
    omuPrimitive* ModelFromNastranInputFile(omuArguments&) const;
    // inheritted method to modify command path to trigger Mdb query (not mdb)
    virtual QString CommandPath(const QString&, const QString&, omuArguments& args) const;

private:

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef ajbK_MdbFragment_h
