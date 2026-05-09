/* -*- mode: c++ -*- */
#ifndef odaSectionAssignmentIntObj_h
#define odaSectionAssignmentIntObj_h

#include <omuInterfaceObj.h>
#include <odaShortcut.h>
#include <odbSectionAssignment.h>

//
// Forward declarations 
//

//
// Class definition
//

class odaSectionAssignmentIntObj : public omuInterfaceObj
{
public:
    odaSectionAssignmentIntObj(
        const odaShortcut& sc,
        const odbSectionAssignment&
    );
    odaSectionAssignmentIntObj(const odaSectionAssignmentIntObj& copy);
    ~odaSectionAssignmentIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    // Methods on object

    // Member access methods
    omuPrimitive* GetRegion();
    omuPrimitive* GetSectionName();
    omuPrimitive* GetOffset();
    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    inline odbSectionAssignment& assignment() { return sectAssign; }

    const omuShortcut& BaseShortcut() const { return shortcut; }

private:
    odbSectionAssignment sectAssign;
    odaShortcut shortcut;
};

#endif  // #ifdef odaSectionAssignmentIntObj_h