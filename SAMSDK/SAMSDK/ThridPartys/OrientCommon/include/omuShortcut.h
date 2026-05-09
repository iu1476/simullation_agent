#ifndef omuShortcut_h
#define omuShortcut_h


#include <QString>
#include <cowCOW.h>
//
// Forward Declarations
//
class omuShortcutImpl;
COWCOW2_DECL(omuShortcutImpl, cowVirtual);

class omuShortcutImpl
{
public:
    virtual ~omuShortcutImpl();

    // Return the name of the object
    virtual QString Name() const = 0;

    // Return the path of the object
    virtual QString Path() const = 0;

    // Return the path of the object in Python API
    // - usually same as Path, but not in ddr_Shortcut
    virtual QString PythonPath() const;

    // true if the object is in a model
    virtual bool InModel() const = 0;

    // true if the object is in an odb
    virtual bool InOdb() const = 0;

    // true if the object is in the session
    virtual bool InSession() const = 0;

    virtual omuShortcutImpl* Copy() const = 0;

};

// Abstract base class for omu_Shortcut

class omuShortcutBase
{
public:
    omuShortcutBase() {}

    virtual ~omuShortcutBase() {}

    virtual bool HasValue() const = 0;

    virtual QString Name() const = 0;

    virtual QString Path() const = 0;

    virtual QString PythonPath() const = 0;

};

class omuShortcut : public omuShortcutBase
{
public:

    // Constructors
    omuShortcut(const omuShortcutImpl& implSC)
        : impl(implSC) { }

    omuShortcut()
        : impl(0) {}

    virtual bool HasValue() const;

    // Return the name of the object referred to by this shortcut.
    // The name is either:
    //    1. The name of the member in the parent object
    //    2. The name of the object in the repository.
    //    3. The index of the object in a sequence.
    virtual QString Name() const;

    // Return the path to the object referred to by this shortcut
    // The path is a concatenation of name of all the objects in the
    // parent-child relations that make up this shortcut.
    virtual QString Path() const;

    virtual QString PythonPath() const;

    // true if the object is in a model
    // false if the object is not a model object.
    virtual bool InModel() const;

    virtual bool InOdb() const;

    virtual bool InSession() const;

    // equality. Two shortcuts are equal if they have the same path
    bool operator==(const omuShortcut& rhs) const;

    bool operator!=(const omuShortcut& rhs) const {
        return !operator==(rhs);
    }

protected:
    cowCOW<omuShortcutImpl, cowVirtual<omuShortcutImpl> >  impl;

private:
};    


#endif