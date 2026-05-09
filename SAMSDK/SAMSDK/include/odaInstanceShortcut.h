/*   -*- mode: c++ -*-   */
#ifndef odaInstanceShortcut_h
#define odaInstanceShortcut_h

// Begin Local Includes
#include <odaShortcut.h>
#include <odbInstance.h>

//
// SECTION: Forward declarations 
//

//
// Declare the odaInstanceShortcut
//
odaSHORTCUT_DECL(odbInstance, odaInstanceShortcut);

class odaInstanceShortcutImpl : public odaShortcutImpl<odbInstance>
{
public:
    odaInstanceShortcutImpl(const odaShortcut& ps, odbInstance& pi)
        : odaShortcutImpl<odbInstance>(ps), theInstance(pi), name(pi.name())
    {};

    odaInstanceShortcutImpl(const odaInstanceShortcutImpl& copy)
        : odaShortcutImpl<odbInstance>(copy), name(copy.name),
        theInstance(copy.theInstance) {};

    virtual odbInstance& Get() const;
    virtual omuShortcutImpl* Copy() const;

    // Return the name of the object, see the odaShortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the odaShortcut for description
    virtual QString Path() const;

private:
    odbInstance& theInstance;
    QString name;  // save this for safety
};

#endif