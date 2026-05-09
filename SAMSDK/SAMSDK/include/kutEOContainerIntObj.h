/*   -*- mode: c++ -*-   */
#ifndef kutEOContainerIntObj_h
#define kutEOContainerIntObj_h

// Begin local includes
#include <omuDictIntObjInst.h>
#include <basShortcut.h>

// Forward declarations

// Class definition

template <class Key, class EOContainer>
class kutEOContainerIntObj : public omuDictIntObjABC<Key>
{
public:

    kutEOContainerIntObj(const basShortcut<EOContainer>&);
    virtual ~kutEOContainerIntObj();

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
    virtual bool ProcessDeltaQuery() const;
    virtual omuPrimitive* SummaryRow(const Key&, int&) const;

    virtual omuPrimitive* Summary() const;

    virtual omuPrimitive* Copy() const;

    const basShortcut<EOContainer>& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const { return shortcut; }

    // Return interface object given the name

    virtual omuPrimitive* GetIntObj(const Key&) const;

protected:

    // Data member

    basShortcut<EOContainer> shortcut;
};

#define KUTEO_CONTAINER_INT_OBJ_DECL(CONTAINER,NAME)\
basSHORTCUT_DECL(CONTAINER, NAME ## Shortcut);\
typedef kutEOContainerIntObj<QString,CONTAINER> NAME;

#define KUTEO_CONTAINER_INT_OBJ_IMPL(CONTAINER,NAME)\
basSHORTCUT_IMPL(CONTAINER, NAME ## Shortcut);\
template class kutEOContainerIntObj<QString,CONTAINER>;

#define KUTEO_GENERIC_CONTAINER_INT_OBJ_DECL(KEY,CONTAINER,NAME)\
basSHORTCUT_DECL(CONTAINER, NAME ## Shortcut);\
typedef kutEOContainerIntObj<KEY,CONTAINER> NAME;

#define KUTEO_GENERIC_CONTAINER_INT_OBJ_IMPL(KEY,CONTAINER,NAME)\
basSHORTCUT_IMPL(CONTAINER, NAME ## Shortcut);\
template class kutEOContainerIntObj<KEY,CONTAINER>;

#endif
