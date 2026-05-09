/*   -*- mode: c++ -*-   */
#ifndef basShortcut_h
#define basShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: bas_Shortcut.h
//
// Description:  Shortcut templates
//
//
// Requirments
//   1. Need to encapsulate the path to an object in the Basis
//      so that each interface object does not have to traverse the 
//      entire path.
//   2. Allow interface objects to be used on more than one place in the
//      data model. Forexample sketches appear in more than path in the data
//      mode.
//
// Shortcut Class
//
//    a prescribed interface to an object in a context. This is an abstract
//    interface. Interface objects will hold instances of these objects. 
//    This abstraction is designed primarily to address requirement #2. 
//    The interface object does not have to know the location of the
//    object, it need only hold the abstract type.
//    ex.
//       class foo_FooIntObj {
//         public:
//           foo_FooIntObj(const & Shortcut<Foo> c);
//         private:
//           Shortcut<Foo> shortcut;
//    
//
// MemberShortcut Class
//
//   A membershortcut is a shortcut to an object instance in a parent 
//   object. These are again just the interface, the template provides
//   no implementation the user of this template must do that.
//

// Begin local includes

#include <QString>
#include <basMdb.h>
#include <cowCOW.h>
#include <omuShortcut.h>

// Forward declarations
class basNewModel;
template <class Child> class basShortcut;
typedef basShortcut<basNewModel> basNewModelShortcut;

// Class definition

// Shortcut

template <class Child>
class basShortcutImpl:  public omuShortcutImpl
{
  public:
    virtual ~basShortcutImpl();
    virtual const Child& ConstGet(const basMdb&) const = 0;
    virtual Child& Get(basMdb&) const = 0;


    // if the object is in the model return a shortcut to that model,
    // see the bas_Shortcut for description
    virtual basNewModelShortcut ModelShortcut() const = 0;

    bool InOdb() const { return false; }
    bool InSession() const { return false; }

};

template <class Child>
class basShortcut :  public omuShortcut
{
  public:
    basShortcut(const basShortcutImpl<Child> &implSC) 
	: omuShortcut(implSC) { }

    basShortcut() { }

    const Child& ConstGet(const basMdb& mdb) const 
    { return ((basShortcutImpl<Child> &)impl.ConstGet()).ConstGet(mdb); }
    Child& Get(basMdb& mdb) const
    { return ((basShortcutImpl<Child> &)impl.ConstGet()).Get(mdb); }

    bool InModel() const;

    // if the object is in the model return a shortcut to that model,
    basNewModelShortcut ModelShortcut() const;
private:
};


// Member

template <class Parent, class Child, int Inst>
class basMemberShortcut: public basShortcutImpl<Child>
{
  public:
    virtual ~basMemberShortcut();

    basMemberShortcut(const basShortcut<Parent>& p): parent(p) {}

    virtual omuShortcutImpl* Copy() const;

    // No implementation of these supplied by the template
    // must be implemented by the instantiation.

    virtual const Child& ConstGet(const basMdb&) const;
    virtual Child& Get(basMdb&) const;

    basShortcut<Parent> ParentShortcut() const { return parent; }

    Parent& GetParent(basMdb& mdb) const 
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

  private:

    basShortcut<Parent> parent;
};

// Dictionary member shortcut

template <class Parent, class Child, int Inst>
class basDictionaryShortcut: public basShortcutImpl<Child>
{
  public:
    virtual ~basDictionaryShortcut();

    basDictionaryShortcut(const basShortcut<Parent>& p, const QString& n)
	: parent(p), name(n) {}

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

private:

    QString name;
    basShortcut<Parent> parent;
};

// Sequence member shortcut

template <class Parent, class Child, int Inst>
class basSequenceShortcut: public basShortcutImpl<Child>
{
  public:
    virtual ~basSequenceShortcut();

    basSequenceShortcut(const basShortcut<Parent>& p, int n)
	: parent(p), index(n) {}

    virtual omuShortcutImpl* Copy() const;

    // Possible to provide a default implementation if cow_Sequence is used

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

  private:

    int index;
    basShortcut<Parent> parent;
};

///////////////////////////////////////////////////////
// Instantiation macros.
//
//    macros are included to simplify the instantiation of these 
//    templates.
// Use the *_ADD macros to instantiate a shortcut that has already been 
// typedef'd.  For example, if a class had two data members that were both
// of the same object type, you would use the normal macro to instantiate
// the shortcut to the first object, and the ADD macro with the INST set 
// to 2 to instantiate the shortcut to the second object.
//
#define basSHORTCUT_DECL(CHILD,ALIAS) \
typedef basShortcut<CHILD> ALIAS;\
typedef basShortcutImpl<CHILD> CHILD ## BASIMPLSC;\
COWCOW2_DECL(CHILD ## BASIMPLSC,cowVirtual);

#define basSHORTCUT_IMPL(CHILD,ALIAS) \
template class basShortcut<CHILD>;\
template class basShortcutImpl<CHILD>;\
COWCOW2_IMPL(CHILD ## BASIMPLSC,cowVirtual);

// For the MemberShortcut, a macro is included to hide the instantiation
// of the COW used in the implementation.
#define basMEMBER_SHORTCUT_DECL(PARENT,CHILD,ALIAS) \
typedef basMemberShortcut<PARENT,CHILD,1> ALIAS;

#define basMEMBER_SHORTCUT_DECL_ADD(PARENT,CHILD,INST,ALIAS) \
typedef basMemberShortcut<PARENT,CHILD,INST> ALIAS;

#define basMEMBER_SHORTCUT_IMPL(PARENT,CHILD,ALIAS) \
template class basMemberShortcut<PARENT,CHILD,1>;

#define basMEMBER_SHORTCUT_IMPL_ADD(PARENT,CHILD,INST,ALIAS) \
template class basMemberShortcut<PARENT,CHILD,INST>;

// The dictionary shortcut also has a macro included to hide the
// instantiation of the COW used in the implementation.
#define basDICTIONARY_SHORTCUT_DECL(PARENT,CHILD,ALIAS) \
typedef basDictionaryShortcut<PARENT,CHILD,1> ALIAS;

#define basDICTIONARY_SHORTCUT_DECL_ADD(PARENT,CHILD,INST,ALIAS) \
typedef basDictionaryShortcut<PARENT,CHILD,INST> ALIAS;

#define basDICTIONARY_SHORTCUT_IMPL(PARENT,CHILD,ALIAS) \
template class basDictionaryShortcut<PARENT,CHILD,1>;

#define basDICTIONARY_SHORTCUT_IMPL_ADD(PARENT,CHILD,INST,ALIAS) \
template class basDictionaryShortcut<PARENT,CHILD,INST>;

// The sequence shortcut also has a macro included to hide the
// instantiation of the COW used in the implementation.
#define basSEQUENCE_SHORTCUT_DECL(PARENT,CHILD,ALIAS) \
typedef basSequenceShortcut<PARENT,CHILD,1> ALIAS;

#define basSEQUENCE_SHORTCUT_DECL_ADD(PARENT,CHILD,INST,ALIAS) \
typedef basSequenceShortcut<PARENT,CHILD,INST> ALIAS;

#define basSEQUENCE_SHORTCUT_IMPL(PARENT,CHILD,ALIAS) \
template class basSequenceShortcut<PARENT,CHILD,1>;

#define basSEQUENCE_SHORTCUT_IMPL_ADD(PARENT,CHILD,INST,ALIAS) \
template class basSequenceShortcut<PARENT,CHILD,INST>;

#endif
