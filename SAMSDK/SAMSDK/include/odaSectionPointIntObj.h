/* -*- mode: c++ -*- */
#ifndef odaSectionPointIntObj_h
#define odaSectionPointIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <odbSectionPoint.h>
#include <odaShortcut.h>

//
// SECTION: Forward declarations 
//
class omuPrimNumber;


//
// SECTION: Class definition
//

class odaSectionPointIntObj : public omuInterfaceObj
{
public:
    odaSectionPointIntObj(const odaShortcut& sc, const odbSectionPoint&);
    odaSectionPointIntObj(const odaSectionPointIntObj& copy);
    ~odaSectionPointIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    // Methoda on object

    // Member access methoda
    omuPrimitive* GetNumber();
    omuPrimitive* GetDescription();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    inline odbSectionPoint sectionPoint() const { return _sectionPoint; }

    const omuShortcut& BaseShortcut() const { return shortcut; }

private:
    odbSectionPoint _sectionPoint;
    odaShortcut shortcut;
};

#endif  // #ifdef odaSectionPointIntObj_h