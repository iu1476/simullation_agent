#ifndef kmaKDepvarIntObj_h
#define kmaKDepvarIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kmaKDepvarIntObj
//

// Begin local includes
#include <kmaCDepvar.h>
#include <kmaKMaterialOptionIntObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kmaKDepvarIntObj : public kmaKMaterialOptionIntObj
{
public:
    kmaKDepvarIntObj(const kmaKMaterialOptionShortcut& shortcut);
    kmaKDepvarIntObj();
    kmaKDepvarIntObj(const kmaKDepvarIntObj& copy);
    kmaKDepvarIntObj(omuArguments&);
    virtual ~kmaKDepvarIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetDeleteVar() const;
    omuPrimitive* GetN() const;

    static const char* TypeName();
    const kmaCDepvar* GetPointer() const { return (kmaCDepvar*)pointer; }
    void SetPointer(kmaCDepvar* ptr) { pointer = ptr; }
    virtual QString FullRepr() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kmaCDepvar* ConstructObject(omuArguments& args);


private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[3];
};

#endif // kmaKDepvarIntObj_h