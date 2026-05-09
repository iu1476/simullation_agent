/* -*- mode: c++ -*- */
#ifndef odaSectionCatIntObj_h
#define odaSectionCatIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <odbSectionCategory.h>
#include <odaShortcut.h>

//
// SECTION: Forward declarations 
//
class omuPrimNumber;


//
// SECTION: Class definition
//

class odaSectionCatIntObj : public omuInterfaceObj
{
public:
    odaSectionCatIntObj(
        const odaShortcut& sc,
        odbSectionCategory&
    );

    odaSectionCatIntObj(
        const odaShortcut& sc,
        odbSectionCategory,
        bool orphaned
    );

    odaSectionCatIntObj(const odaSectionCatIntObj& copy);
    ~odaSectionCatIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    // Methoda on object
    omuPrimitive* ConstructSectionPoint(omuArguments& args);

    // Member access methoda
    omuPrimitive* GetName();
    omuPrimitive* GetDescription();
    omuPrimitive* GetSectionPoints();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;


    odbSectionCategory& theObject();
    const odbSectionCategory& constObject() const;

    const omuShortcut& BaseShortcut() const { return shortcut; }

private:
    odbSectionCategory& SectionCatRef;
    odbSectionCategory SectionCatObj;
    bool Orphaned;
    odaShortcut shortcut;
};

#endif  // #ifdef odaSectionCatIntObj_h