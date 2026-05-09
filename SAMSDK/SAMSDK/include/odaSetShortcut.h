/*   -*- mode: c++ -*-   */
#ifndef odaSetShortcut_h
#define odaSetShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: odaSetShortcut.h
//
// Description:  short cut for odaSetIntObj.  Includes instance name.
//

// Begin Local Includes
#include <odaShortcut.h>
#include <QString>

//
// SECTION: Forward declarations 
//
class odbSet;

//
//
// Get is not implemented on this shortcut.
//
class odaSetShortcutImpl : public odaShortcutBaseImpl
{
public:
    odaSetShortcutImpl(
        const odaShortcut& ps,
        const odbSet& s,
        QString in = "")
        : odaShortcutBaseImpl(ps), theSet(s), instanceName(in) {};

    odaSetShortcutImpl(const odaSetShortcutImpl& copy)
        : odaShortcutBaseImpl(copy),
        theSet(copy.theSet),
        instanceName(copy.instanceName) {};

    virtual omuShortcutImpl* Copy() const;

    // Return the name of the object, see the odaShortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the odaShortcut for description
    virtual QString Path() const;

    QString InstanceName() const;

private:
    const odbSet& theSet; // 32, 4
    const QString instanceName; // 40, 5
};


class odaSetShortcut : public odaShortcut
{
public:
    odaSetShortcut(const odaSetShortcutImpl& implSC)
        : odaShortcut(implSC) {}
    QString InstanceName()
    {
        return ((odaSetShortcutImpl&)impl.ConstGet()).InstanceName();
    }
};

#endif