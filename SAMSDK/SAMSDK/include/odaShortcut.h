/*   -*- mode: c++ -*-   */
#ifndef odaShortcut_h
#define odaShortcut_h

// Begin local includes

#include <QString>
#include <cowCOW.h>
#include <omuShortcut.h>

// Forward declaration
class odbOdb;
class odaShortcut;
class odaShortcutBaseImpl;

// Class definition

//
// Shortcut Classes
//

// odaShortcut.
// Non-template base class for template odb shortcuts

class odaShortcut : public omuShortcut
{
public:
    // Describe the location of the odb, to get the repr
    // correct in odaOdbShortcut.
    enum rootEnm {
        ODB_ACCESS,
        SESSION_ODBS,
        SESSION_SCRATCH
    };

public:
    odaShortcut(const omuShortcutImpl& implSC);

    odaShortcut() : omuShortcut() {}

    virtual odaShortcut OdbShortcut() const;
    virtual odbOdb& GetOdb() const;

    virtual odaShortcut ParentShortcut() const;
};

// odaShortcutBaseImpl.
// Non-template base class for template oda shortcut impls

class odaShortcutBaseImpl : public omuShortcutImpl
{
public:
    odaShortcutBaseImpl(const odaShortcut& sc);
    odaShortcutBaseImpl(const odaShortcutBaseImpl& copy)
        : parentShortcut(copy.parentShortcut) {}

    virtual ~odaShortcutBaseImpl();

    // virtual omuShortcutImpl* Copy() const;

    // if the object is in an Odb, return the odaOdbShortcut.
    virtual odaShortcut OdbShortcut() const;
    virtual odbOdb& GetOdb() const;
    bool InOdb() const { return true; }
    bool InModel() const { return false; }
    bool InSession() const { return false; }

    odaShortcut ParentShortcut() const
    {
        return parentShortcut;
    }

protected:
    odaShortcutBaseImpl() {}
    odaShortcut parentShortcut;
};



//
// Shortcut Templates
//

template <class Child>
class odaShortcutImpl : public odaShortcutBaseImpl
{
public:
    odaShortcutImpl(const odaShortcut& sc)
        : odaShortcutBaseImpl(sc) {}

    virtual ~odaShortcutImpl();

    // the terminal shortcut depends on Odb which is not const,
    // so don't think we can have a ConstGet.
    virtual Child& Get() const = 0;

protected:
    odaShortcutImpl() // used by terminal shortcut
        : odaShortcutBaseImpl() {}
};

//
// Shortcut Abstract Base Class template for shortcuts that require Get
//
template <class Child>
class odaShortcutABC : public odaShortcut
{
public:
    odaShortcutABC(const odaShortcutImpl<Child>& implSC) :
        odaShortcut(implSC) {}

    Child& Get() const
    {
        return ((odaShortcutImpl<Child> &)impl.ConstGet()).Get();
    }

protected:
    odaShortcutABC() { }
};


///////////////////////////////////////////////////////
// Instantiation macros.
//
//    macros are included to simplify the instantiation of these 
//    templates.
//
//
//
#define odaSHORTCUT_DECL(CHILD,ALIAS) \
typedef odaShortcutABC<CHILD> ALIAS;\
typedef odaShortcutImpl<CHILD> CHILD ## ODBIMPLSC;\
COWCOW2_DECL(CHILD ## ODBIMPLSC,cowVirtual);


#define odaSHORTCUT_IMPL(CHILD,ALIAS) \
template class odaShortcutABC<CHILD>;\
template class odaShortcutImpl<CHILD>;\
COWCOW2_IMPL(CHILD ## ODBIMPLSC,cowVirtual);

#endif