/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odaElementIntObj.h
// 
// Description:
//

#ifndef odaElementIntObj_h
#define odaElementIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <odbElement.h>
#include <odaShortcut.h>
#include <QString>


//
// SECTION: Forward declarations 
//


//
// SECTION: Class definition
//

class odaElementIntObj : public omuInterfaceObj
{
public:
    odaElementIntObj( const odaShortcut &sc, const odbElement& );
    odaElementIntObj( const odaElementIntObj  &copy );
    ~odaElementIntObj();

    // used for dynamic typing.
    static const char *TypeName();

    // Methods on object

    // Member access methoda
    omuPrimitive*  GetLabel();
    omuPrimitive*  GetType();
    omuPrimitive*  GetConnect();
    omuPrimitive*  GetSectionCat();
    omuPrimitive*  GetInstanceName();
    omuPrimitive*  GetInstanceNamesForNodes();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const;

    inline odbElement element() const {return _element;}
    QString getPartName() const;

    const omuShortcut &BaseShortcut() const { return shortcut;}
    
private:
    odbElement _element;
    odaShortcut shortcut;
};

#endif  // #ifdef odaElementIntObj_h
