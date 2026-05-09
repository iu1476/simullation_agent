/*   -*- mode: c++ -*-   */
#ifndef odaEOContainerIntObj_h
#define odaEOContainerIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kut_EOContainerIntObj.h
//
// Description:  Template for EO container interface object
//

// Begin local includes

#include <omuDictIntObjInst.h>
#include <ddrShortcut.h>

// Forward declarations

// Class definition

template <class Key, class EOContainer>
class odaEOContainerIntObj : public omuDictIntObjABC<Key>
{
public:

    odaEOContainerIntObj(const ddrShortcut<EOContainer>&);
    virtual ~odaEOContainerIntObj();

    // Dictionary functions

    virtual int Length() const;
    virtual omuPrimitive* Subscript(const Key& key) const;
    virtual int Assign(const Key& key, omuPrimitive* value);
    virtual int Remove(const Key& key);

    virtual omuPrimList* Values() const;
    virtual cowList<Key> Keys() const;
    virtual omuPrimList* Items() const;

    virtual bool HasKey(const Key&) const;
    virtual omuPrimitive* ChangeKey(const Key&, const Key&);
    virtual bool AdditionalChangeKeyVerification(const Key&, const Key&) const;

    virtual omuPrimitive* Summary() const;

    virtual omuPrimitive* Copy() const;

    const ddrShortcut<EOContainer>& Shortcut() const { return shortcut; }

    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }

    // Return interface object given the name

    omuPrimitive* GetIntObj(const Key&) const;

protected:

    // Data member
    ddrShortcut<EOContainer> shortcut;
};

#define ODAEO_CONTAINER_INT_OBJ_DECL(CONTAINER,NAME)\
typedef odaEOContainerIntObj<QString,CONTAINER> NAME;

#define ODAEO_CONTAINER_INT_OBJ_IMPL(CONTAINER,NAME)\
template class odaEOContainerIntObj<QString,CONTAINER>;

#define ODAEO_GENERIC_CONTAINER_INT_OBJ_DECL(KEY,CONTAINER,NAME)\
typedef odaEOContainerIntObj<KEY,CONTAINER> NAME;

#define ODAEO_GENERIC_CONTAINER_INT_OBJ_IMPL(KEY,CONTAINER,NAME)\
template class odaEOContainerIntObj<KEY,CONTAINER>;

#endif