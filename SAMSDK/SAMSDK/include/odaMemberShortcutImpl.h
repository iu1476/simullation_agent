/* -*- mode: c++ -*- */
#ifndef odaMemberShortcutImpl_h
#define odaMemberShortcutImpl_h

//
// Begin Local Includes
//
#include <odaShortcut.h>

//
// Forward Declarations
//

//
//

// Simple member name shortcut

class odaMemberShortcutImpl : public odaShortcutBaseImpl
{
public:
    odaMemberShortcutImpl(const odaShortcut& p, const QString& n)
        : odaShortcutBaseImpl(p), name(n) {}

    virtual ~odaMemberShortcutImpl();

    virtual omuShortcutImpl* Copy() const;

    virtual QString Name() const;  // Name of item at the shortcut's end
    virtual QString Path() const;  // Path up to and including name

private:
    QString name;
};

#endif  // #ifdef odbMemberShortcutImpl_h