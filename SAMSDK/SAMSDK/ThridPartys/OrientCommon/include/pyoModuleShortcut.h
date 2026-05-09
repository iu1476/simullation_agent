/*   -*- mode: c++ -*-   */
#ifndef pyoModuleShortcut_h
#define pyoModuleShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: pyoModuleShortcut.h
//
// Description:  Shortcut templates
//
// Non-template shortcut class for classes derived from pyoModule
// This is a terminal shortcut.  It has no parent.
//
// Requirements
//   1. Need to encapsulate the path to an object that is not necessarily
//      in mdb or odb.
//   3. Return the Path in Python, i.e. sys.modules['moduleName']
//
//

// Begin local includes

#include <QString>
#include <cowCOW.h>
#include <omuShortcut.h>

// Forward declaration
class pyoModuleShortcut;
class pyoModuleShortcutImpl;

// Class definition

//
// Shortcut Classes
//

// pyoModuleShortcutImpl.

class pyoModuleShortcutImpl :  public omuShortcutImpl
{
public:
    pyoModuleShortcutImpl(const QString &_name)
        : name(_name) {}
    
    //pyoModuleShortcutImpl(const pyoModuleShortcut &sc);
    //pyoModuleShortcutImpl(const pyoModuleShortcutImpl &copy);

    virtual ~pyoModuleShortcutImpl();
    
    // Return the name of the object
    virtual QString Name() const { return name; }

    // Return the path of the object
    virtual QString Path() const;

    bool InOdb() const { return false; }
    bool InModel() const { return false; }
    bool InSession() const { return false; }

    virtual omuShortcutImpl* Copy() const;

protected:
    pyoModuleShortcutImpl() {}

private:
    QString name;
};


// pyoModuleShortcut.

class pyoModuleShortcut :  public omuShortcut
{
public:
    pyoModuleShortcut(const pyoModuleShortcutImpl &implSC)
        : omuShortcut(implSC) {} 
    
    pyoModuleShortcut() : omuShortcut() {}
};


#endif














