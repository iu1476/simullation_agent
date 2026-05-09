/*   -*- mode: c++ -*-   */
#ifndef basIdDictionaryShortcut_T
#define basIdDictionaryShortcut_T

///////////////////////////////////////////////////////////////////////////////
//
// File Name: basIdDictionaryShortcut.T
//
// Description:  id dictionary based shortcut
//
// implementation of some of the members.


// Begin Local Includes
#include <basIdDictionaryShortcut.h>
#include <basBasis.h>
#include <basMdb.h>
#include <cowCOW.T>
#include <omuSquareBracket.h>
#include <nexExceptionHandling.h>
#include <omuAccessErrorException.h>
//
// Id Dictionary shortcut
//
//
template <class Parent, class Child>
basIdDictionaryShortcut<Parent,Child>::~basIdDictionaryShortcut()
{ 
}

template <class Parent, class Child>
omuShortcutImpl*
basIdDictionaryShortcut<Parent,Child>::Copy() const 
{ 
    return new basIdDictionaryShortcut<Parent,Child>(*this);
}

template <class Parent, class Child>
const Child&
basIdDictionaryShortcut<Parent,Child>::ConstGet(const basMdb& mdb) const 
{
    const Parent &parent = ConstGetParent(mdb);

    if (!parent.IsMember(id))
        SAM_THROW(omuAccessErrorException(name));

    QString key = parent.GetKey(id);

    return parent.ConstGet(key);
}

template <class Parent, class Child>
Child& 
basIdDictionaryShortcut<Parent,Child>::Get(basMdb& mdb) const 
{ 
    Parent &parent = GetParent(mdb);

    if (!parent.IsMember(id))
        SAM_THROW(omuAccessErrorException(name));

    QString key = parent.GetKey(id);

    return parent.Get(key);
}

template <class Parent, class Child>
QString basIdDictionaryShortcut<Parent,Child>::Name() const 
{
    //  NOTE: THIS COULD CAUSE KEY ERROR FOR NEWLY ADDED DATA
    //  IF A REPLACE HAS NOT OCCURED
    const basMdb& mdb = basBasis::Instance()->Fetch();
    const Parent& parent = ConstGetParent(mdb);

    if (!parent.IsMember(id))
        SAM_THROW(omuAccessErrorException(name));

    return parent.GetKey(id);
}

template <class Parent, class Child>
QString
basIdDictionaryShortcut<Parent,Child>::Path() const 
{
    return parent.Path() + omuSquareBracket(Name());
}

template <class Parent, class Child>
bool 
basIdDictionaryShortcut<Parent,Child>::InModel() const
{
    // This method is specialized in the module shortcut to return true.
    return parent.InModel();
}

template <class Parent, class Child>
basNewModelShortcut basIdDictionaryShortcut<Parent,Child>::ModelShortcut() const
{
    // This method is specialized in the module shortcut to return 
    // the model shortcut
    return parent.ModelShortcut();
}

template <class Parent, class Child>
QString
basIdDictionaryShortcut<Parent,Child>::GetKey(uint idnum) const 
{
    //  NOTE: THIS COULD CAUSE KEY ERROR FOR NEWLY ADDED DATA
    //  IF A REPLACE HAS NOT OCCURED
    const basMdb& mdb = basBasis::Instance()->Fetch();
    const Parent& parent = ConstGetParent(mdb);

    if (!parent.IsMember(idnum))
        SAM_THROW(omuAccessErrorException(""));
    return parent.GetKey(idnum);
}

template <class Parent, class Child>
uint basIdDictionaryShortcut<Parent,Child>::GetID(const QString& k) const 
{
    //  NOTE: THIS COULD CAUSE KEY ERROR FOR NEWLY ADDED DATA
    //  IF A REPLACE HAS NOT OCCURED
    basMdb mdb = basBasis::Instance()->Fetch();
    const Parent &parent = ConstGetParent(mdb);

    if (!parent.IsMember(k))
        SAM_THROW(omuAccessErrorException(k));
    return parent.GetID(k);
}

#endif
