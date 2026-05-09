/*   -*- mode: c++ -*-   */
#ifndef sesKShortcut_h
#define sesKShortcut_h

// Begin local includes

#include <QString>
#include <cowCOW.h>
#include <omuShortcut.h>

// Forward declarations
class sesKSessionState;

// Class definition

// Shortcut

template <class Child>
class sesKShortcutImpl : public omuShortcutImpl
{
public:
    virtual ~sesKShortcutImpl();
    virtual const Child& ConstGet(const sesKSessionState&) const = 0;
    virtual Child& Get(sesKSessionState&) const = 0;
    bool InModel() const;
    bool InOdb() const { return false; }
    bool InSession() const { return false; }
};

template <class Child>
class sesKShortcut : public omuShortcut
{
public:
    sesKShortcut(const sesKShortcutImpl<Child>& implSC) :
        omuShortcut(implSC) {}

    sesKShortcut() { }

    const Child& ConstGet(const sesKSessionState& session) const
    {
        return ((sesKShortcutImpl<Child> &)impl.ConstGet()).ConstGet(session);
    }
    Child& Get(sesKSessionState& session) const
    {
        return ((sesKShortcutImpl<Child> &)impl.ConstGet()).Get(session);
    }

    // true if the object is in a model
    // false if the object is not a model object.
    bool InModel() const;

private:
};


// Member

template <class Parent, class Child>
class sesKMemberShortcut : public sesKShortcutImpl<Child>
{
public:

    virtual ~sesKMemberShortcut();
    sesKMemberShortcut(const sesKShortcut<Parent>& p) { parent = p; }

    virtual omuShortcutImpl* Copy() const;

    // No implementation of these supplied by the template
    // must be implemented by the instantiation.

    virtual const Child& ConstGet(const sesKSessionState&) const;
    virtual Child& Get(sesKSessionState&) const;

    Parent& GetParent(sesKSessionState& session) const
    {
        return parent.Get(session);
    }
    const Parent& ConstGetParent(const sesKSessionState& session) const
    {
        return parent.ConstGet(session);
    }

    virtual QString Name() const;  // Name of item at the shortcut's end
    virtual QString Path() const;  // Path up to and including name

private:

    sesKShortcut<Parent> parent;
};

// Dictionary member shortcut

template <class Parent, class Child, class Key>
class sesKDictionaryShortcut : public sesKShortcutImpl<Child>
{
public:

    virtual ~sesKDictionaryShortcut();

    sesKDictionaryShortcut(const sesKShortcut<Parent>& p, const Key& n)
    {
        parent = p; name = n;
    }

    virtual omuShortcutImpl* Copy() const;

    // Possible to provide a default implementation here if cowMap is used

    virtual const Child& ConstGet(const sesKSessionState& session) const;
    virtual Child& Get(sesKSessionState& session) const;

    Parent& GetParent(sesKSessionState& session) const
    {
        return parent.Get(session);
    }
    const Parent& ConstGetParent(const sesKSessionState& session) const
    {
        return parent.ConstGet(session);
    }

    virtual QString Name() const;  // Name of item at the shortcut's end
    virtual QString Path() const;  // Path up to and including name

private:

    Key name;
    sesKShortcut<Parent> parent;
};

///////////////////////////////////////////////////////
// Instantiation macros.
//
//    macros are included to simplify the instantiation of these 
//    templates.
//
//

#define sesKSHORTCUT_DECL(CHILD,ALIAS) \
typedef sesKShortcut<CHILD> ALIAS;\
typedef sesKShortcutImpl<CHILD> CHILD ## SESIMPLSC;\
COWCOW2_DECL(CHILD ## SESIMPLSC,cowVirtual);

#define sesKSHORTCUT_IMPL(CHILD,ALIAS) \
template class sesKShortcut<CHILD>;\
template class sesKShortcutImpl<CHILD>;\
COWCOW2_IMPL(CHILD ## SESIMPLSC,cowVirtual);

// For the MemberShortcut, a macro is included to hide the instantiation
// of the COW used in the implementation.
#define sesKMEMBER_SHORTCUT_DECL(PARENT,CHILD,ALIAS) \
typedef sesKMemberShortcut<PARENT,CHILD> ALIAS;\
sesKSHORTCUT_DECL(PARENT,PARENT ## Shortcut)

#define sesKMEMBER_SHORTCUT_IMPL(PARENT,CHILD,ALIAS) \
template class sesKMemberShortcut<PARENT,CHILD>;\


// The dictionary shortcut also has a macro included to hide the
// instantiation of the COW used in the implementation.
#define sesKDICTIONARY_SHORTCUT_DECL(PARENT,CHILD,KEY,ALIAS) \
typedef sesKDictionaryShortcut<PARENT,CHILD,KEY> ALIAS; \
sesKSHORTCUT_DECL(PARENT,PARENT ## SESShortcut)


#define sesKDICTIONARY_SHORTCUT_IMPL(PARENT,CHILD,KEY,ALIAS) \
template class sesKDictionaryShortcut<PARENT,CHILD,KEY>;\

#endif