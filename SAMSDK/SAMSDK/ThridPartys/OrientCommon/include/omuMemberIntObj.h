/* -*- mode: c++ -*- */
#ifndef omuMemberIntObj_h
#define omuMemberIntObj_h

//
// Begin Local Includes
//
#include <omuShortcut.h>
#include <omuInterfaceObj.h>

//
// Forward Declarations
//
class omuPrimitive;


class omuMemberIntObj : public omuInterfaceObj
{
public:

    //
    // Describe the Type to the omu_Interface.
    // This TypeName should be used for all SeqIntObj's
    // ie derived classes should NOT call DescribeType
    // in their constructor.
    static const char* TypeName() { return "SAMMemberObject"; }


    virtual ~omuMemberIntObj();
    virtual omuPrimitive* Copy() const;

    const omuShortcut& MemShortcut() const { return memShortcut; }
    void SetMemShortcut(const omuShortcut& sc) { memShortcut = sc; }
    const omuShortcut& BaseShortcut() const { return memShortcut; }

    //////////////////////////////////////////////////////////////
    // Member functions
    omuPrimitive* Name();


protected:
    omuMemberIntObj(); // deprecated to add shortcut
    omuMemberIntObj(const omuShortcut&);

private:
    omuShortcut memShortcut;

};

#endif  // #ifdef omu_MemberIntObj_h