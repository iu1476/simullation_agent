/* -*- mode: c++ -*- */
#ifndef kmaKMaterialOptionIntObj_h
#define kmaKMaterialOptionIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <basShortcut.h>
#include <omuPrimNumber.h>

//
// Forward Declarations
//
class omuPrimitive;
class kmaCMaterialOption;

basSHORTCUT_DECL(kmaCMaterialOption, kmaKMaterialOptionShortcut);

class kmaKMaterialOptionIntObj : public omuInterfaceObj
{
public:

    //
    // Describe the Type to the omu_Interface.
    // This TypeName should be used for all SeqIntObjs
    // ie derived classes should NOT call DescribeType
    // in their constructor.
    static const char* TypeName() { return "MaterialOption"; }
    const omuShortcut& BaseShortcut() const { return shortcut; }
    const kmaKMaterialOptionShortcut& Shortcut() const { return shortcut; }
    const kmaCMaterialOption* GetPointer() const { return pointer; }
    virtual ~kmaKMaterialOptionIntObj();
    virtual omuPrimitive* Copy() const;

    virtual omuPrimWrapper* ConstGetWrapper() const { return 0; }
    kmaKMaterialOptionIntObj(const kmaKMaterialOptionIntObj& copy);

protected:
    // Constructors
    kmaKMaterialOptionIntObj();
    kmaKMaterialOptionIntObj(const kmaKMaterialOptionShortcut&);

    kmaKMaterialOptionShortcut shortcut;

    kmaCMaterialOption* pointer;

};
#endif  // #ifdef kmaK_MaterialOptionIntObj_h