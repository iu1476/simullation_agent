/*   -*- mode: c++ -*-   */
#ifndef basIdDictionaryShortcut_h
#define basIdDictionaryShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: bas_IdDictionaryShortcut.h
//
// Description:  id base dictionary shortcut
//
//
// Begin local includes

#include <basShortcut.h>

// Forward declarations

// Class definition


// Id based Dictionary member shortcut

template <class Parent, class Child>
class basIdDictionaryShortcut: public basShortcutImpl<Child>
{
  public:
    virtual ~basIdDictionaryShortcut();

    basIdDictionaryShortcut(
	const basShortcut<Parent>& p, const QString& n, uint idnum)
	: parent(p), name(n), id(idnum) {}

    virtual omuShortcutImpl* Copy() const;

    // Possible to provide a default implementation here if cow_Map is used

    virtual const Child& ConstGet(const basMdb& mdb) const;
    virtual Child& Get(basMdb& mdb) const;

    Parent &GetParent(basMdb& mdb) const
        { return parent.Get(mdb); }
    const Parent& ConstGetParent(const basMdb& mdb) const
        { return parent.ConstGet(mdb); }

    // Return the name of the object, see the bas_Shortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the bas_Shortcut for description
    virtual QString Path() const;
    // true if the object is in a model, see the bas_Shortcut for description
    virtual bool InModel() const;
    // if the object is in the model return a shortcut to that model,
    // see the bas_Shortcut for description
    virtual basNewModelShortcut ModelShortcut() const;

    virtual uint GetID(const QString& k) const;
    virtual QString GetKey(uint id) const ;

private:
    uint id;
    QString name;
    basShortcut<Parent> parent;
};

// The dictionary shortcut also has a macro included to hide the
// instantiation of the COW used in the implementation.
#define basID_DICTIONARY_SHORTCUT_DECL(PARENT,CHILD,ALIAS) \
typedef basIdDictionaryShortcut<PARENT,CHILD> ALIAS; \
basSHORTCUT_DECL(PARENT,PARENT ## Shortcut)


#define basID_DICTIONARY_SHORTCUT_IMPL(PARENT,CHILD,ALIAS) \
template class basIdDictionaryShortcut<PARENT,CHILD>;


#endif
