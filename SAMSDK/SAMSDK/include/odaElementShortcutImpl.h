/*   -*- mode: c++ -*-   */
#ifndef odaElementShortcut_h
#define odaElementShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: odaElementShortcut.h
//
// Description:  short cut to an odbElement.
//

// Begin Local Includes
#include <odaShortcut.h>
#include <odbElement.h>

//
// SECTION: Forward declarations 
//

//
// This uses a copy of the element to find instance name and index.
// The instanceName is required for the path.
// This shortcut does not implement Get()
//
class odaElementShortcutImpl: public odaShortcutBaseImpl
{
  public:
    odaElementShortcutImpl(const odaShortcut &ps, const odbElement &n,
                            QString attrName = "")
        : odaShortcutBaseImpl(ps),
          theElement(n),
          name(attrName) {};

    odaElementShortcutImpl(const odaElementShortcutImpl& copy)
        : odaShortcutBaseImpl(copy),
          theElement(copy.theElement),
          name(copy.name) {};

    virtual omuShortcutImpl* Copy() const;

    // Return the index, see the odaShortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the odaShortcut for description
    virtual QString Path() const;

private:
    const odbElement theElement;
    QString name;  // only used when element not in an instance
};

#endif
