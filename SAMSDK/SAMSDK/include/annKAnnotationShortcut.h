// -*- mode: c++ -*-
#ifndef annKAnnotationShortcut_h
#define annKAnnotationShortcut_h

// Begin local includes
#include <sesKShortcut.h>
#include <annCAnnotationContainer.h>
#include <annKAnnotationRefContainer.h>
#include <sesKViewExtension.h>
#include <basMdb.h>
#include <basShortcut.h>


///////////////////////////////////////////////////////////////////////////
// Shortcuts for annotation references, that are stored in viewports
// and control what annotations are drawn.

sesKSHORTCUT_DECL(annKAnnotationRef, annKAnnotationRefShortcut);
sesKSHORTCUT_DECL(annKAnnotationRefContainer, annKAnnotationRefContainerShortcut);
sesKMEMBER_SHORTCUT_DECL(sesKViewExtension, annKAnnotationRefContainer, annKAnnotationRefContainerInViewportShortcut);

class annKAnnotationRefInAnnotationRefContainerShortcut
    : public sesKShortcutImpl<annKAnnotationRef>
{
public:
    annKAnnotationRefInAnnotationRefContainerShortcut(
        const annKAnnotationRefContainerShortcut &p, int i )
        : parent(p),
          index(i)
        {}

    const annKAnnotationRef& ConstGet( const sesKSessionState& session ) const;
    annKAnnotationRef& Get( sesKSessionState& session ) const;

    annKAnnotationRefContainer &GetParent( sesKSessionState &session ) const
        { return parent.Get(session); }
    const annKAnnotationRefContainer &ConstGetParent( const sesKSessionState &session ) const
        { return parent.ConstGet(session); }

    omuShortcutImpl *Copy() const;
    QString Name() const;
    QString Path() const;

private:
    int index;
    annKAnnotationRefContainerShortcut parent;
};


///////////////////////////////////////////////////////////////////////////
// Shortcuts for annotations in MDB

basSHORTCUT_DECL(annCAnnotation, annKAnnotationMdbShortcut);
basSHORTCUT_DECL(annCAnnotationContainer, annKAnnotationContainerMdbShortcut);


class annKAnnotationContainerMdbShortcutImpl: public basShortcutImpl<annCAnnotationContainer>
{
  public:

    annKAnnotationContainerMdbShortcutImpl(){};

    virtual annCAnnotationContainer& Get(basMdb&) const;
    virtual const annCAnnotationContainer& ConstGet(const basMdb&) const;
    virtual omuShortcutImpl* Copy() const;

    // Return the name of the object, see the bas_Shortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the bas_Shortcut for description
    virtual QString Path() const;

    virtual bool InModel() const;
    virtual basNewModelShortcut ModelShortcut() const;
};

class annKAnnotationInAnnotationContainerMdbShortcut: public basShortcutImpl<annCAnnotation>
{
public:
    annKAnnotationInAnnotationContainerMdbShortcut(
        const annKAnnotationContainerMdbShortcut &p,
        unsigned i )
        : parent(p), id(i)
    {}

    omuShortcutImpl *Copy() const;
    const annCAnnotation &ConstGet( const basMdb & ) const;
    annCAnnotation &Get( basMdb & ) const;

    unsigned Id() const { return id; }
    QString Name() const;
    QString Path() const;

    bool InModel() const;
    basNewModelShortcut ModelShortcut() const;

private:
    unsigned id;
    annKAnnotationContainerMdbShortcut parent;
};


#endif
