/* -*- mode: c++ -*- */
#ifndef odbDictionaryShortcutImpl_h
#define odbDictionaryShortcutImpl_h

//
// Begin Local Includes
//
#include <odaShortcut.h>

class odaDictionaryShortcutImpl : public odaShortcutBaseImpl
{
public:
    odaDictionaryShortcutImpl(
        const odaShortcut& p,
        const QString& n,
        QString dn = ""
    )
        :   odaShortcutBaseImpl(p), 
            name(n), 
            dictName(dn) 
    {

    }

    virtual ~odaDictionaryShortcutImpl();

    virtual omuShortcutImpl* Copy() const;

    virtual QString Name() const;  // Name of item at the shortcut's end
    virtual QString Path() const;  // Path up to and including name

private:
    QString name;
    QString dictName; // empty unless specified
};

#endif  // #ifdef odbDictionaryShortcutImpl_h