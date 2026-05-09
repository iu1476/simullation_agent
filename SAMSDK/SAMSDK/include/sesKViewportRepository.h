/* -*- mode: c++ -*- */
#ifndef sesKViewportRepository_h
#define sesKViewportRepository_h

// Begin Local Includes
#include <sesKViewExtension.h>
#include <sesKShortcut.h>
#include <cowMap.h>

COWMAP_ITER_DECL(int, sesKViewExtension, sesKViewportRepository);
sesKSHORTCUT_DECL(sesKViewportRepository, sesKViewportRepositoryShortcut);

sesKDICTIONARY_SHORTCUT_DECL(sesKViewportRepository, sesKViewExtension, int, sesKViewExtensionInReposShortcutBase);

class sesKViewExtensionInReposShortcut : public sesKViewExtensionInReposShortcutBase
{
public:
    sesKViewExtensionInReposShortcut(const sesKViewportRepositoryShortcut& p, int index)
        : sesKViewExtensionInReposShortcutBase(p, index) {}

    virtual omuShortcutImpl* Copy() const;

    // Override to return the viewport name and not an integer id.
    virtual QString Name() const;
};


class sesKViewportRepositoryShortcutImpl : public sesKShortcutImpl<sesKViewportRepository>
{
public:

    sesKViewportRepositoryShortcutImpl() {};

    virtual sesKViewportRepository& Get(sesKSessionState&) const;
    virtual const sesKViewportRepository& ConstGet(const sesKSessionState&)const;
    virtual omuShortcutImpl* Copy() const;

    // Return the name of the object, see the sesKShortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the sesKShortcut for description
    virtual QString Path() const;
};

#endif  // #ifdef sesKViewportRepository_h
