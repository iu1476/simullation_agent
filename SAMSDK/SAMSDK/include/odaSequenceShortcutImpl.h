/* -*- mode: c++ -*- */
#ifndef odaSequenceShortcutImpl_h
#define odaSequenceShortcutImpl_h

//
// Begin Local Includes
//
#include <odaShortcut.h>

//
// Forward Declarations
//

class odaSequenceShortcutImpl : public odaShortcutBaseImpl
{
public:
    odaSequenceShortcutImpl(const odaShortcut& p, int n, QString sn = "")
        : odaShortcutBaseImpl(p), index(n) {}

    virtual ~odaSequenceShortcutImpl();

    virtual omuShortcutImpl* Copy() const;

    virtual QString Name() const;
    virtual QString Path() const;

private:
    int index;
    QString seqName; // empty unless specified
};

#endif  // #ifdef odaSequenceShortcutImpl_h