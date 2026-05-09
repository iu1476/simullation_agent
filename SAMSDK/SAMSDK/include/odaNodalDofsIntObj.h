/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odaNodalDofsIntObj.h
// 
// Description: contains interface Nodal Degrees of Freedom
//
#ifndef odaNodalDofsIntObj_h
#define odaNodalDofsIntObj_h

//
// System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <odaShortcut.h>
#include <odbNodalDofs.h>

//
// Forward declarations 
//

//
// Class definition
//
class odaNodalDofsIntObj : public omuInterfaceObj
{
public:
    odaNodalDofsIntObj(const odaShortcut &, 
                        const odbNodalDofs &);
    odaNodalDofsIntObj(const odaNodalDofsIntObj &copy);
    ~odaNodalDofsIntObj();

    // used for dynamic typing.
    static const char *TypeName();

    // Methods on object

    // Member access methods
    omuPrimitive* GetNset();
    omuPrimitive* GetDofs();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive *Copy () const;

    const omuShortcut & BaseShortcut() const {return shortcut;}
    
private:
    odbNodalDofs _rndofs;
    odaShortcut shortcut;
};

#endif  // #ifdef odaNodalDofsIntObj_h

