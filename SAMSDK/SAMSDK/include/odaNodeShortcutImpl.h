/*   -*- mode: c++ -*-   */
#ifndef odaNodeShortcut_h
#define odaNodeShortcut_h

// Begin Local Includes
#include <odaShortcut.h>
#include <odbNode.h>

class odaNodeShortcutImpl : public odaShortcutBaseImpl
{
public:
    odaNodeShortcutImpl(
        const odaShortcut& ps,
        const odbNode& n,
        QString attrName = ""
    )
        : odaShortcutBaseImpl(ps),
        theNode(n),
        name(attrName) {};

    odaNodeShortcutImpl(const odaNodeShortcutImpl& copy)
        : odaShortcutBaseImpl(copy),
        theNode(copy.theNode),
        name(copy.name) {};

    virtual omuShortcutImpl* Copy() const;

    // Return the index in the array, see the odaShortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the odaShortcut for description
    virtual QString Path() const;

private:
    const odbNode theNode;
    QString name;
};

#endif