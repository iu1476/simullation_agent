/*   -*- mode: c++ -*-   */
#ifndef ajbKJobContainerShortcut_h
#define ajbKJobContainerShortcut_h

// Begin Local Includes
#include <basShortcut.h>
#include <ajbCJobContainer.h>

basSHORTCUT_DECL(ajbCJobContainer, ajbKJobContainerShortcut);

// This is the terminal shortcut since the job container is in the mdb.
class ajbKJobContainerShortcutImpl : public basShortcutImpl<ajbCJobContainer>
{
public:

    ajbKJobContainerShortcutImpl() {};

    virtual ajbCJobContainer& Get(basMdb&) const;
    virtual const ajbCJobContainer& ConstGet(const basMdb&) const;
    virtual omuShortcutImpl* Copy() const;

    // Return the name of the object, see the bas_Shortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the bas_Shortcut for description
    virtual QString Path() const;

    virtual bool InModel() const;
    virtual basNewModelShortcut ModelShortcut() const;
};

#endif