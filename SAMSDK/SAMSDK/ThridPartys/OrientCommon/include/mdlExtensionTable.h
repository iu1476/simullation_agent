/* -*- mode: c++ -*- */
#ifndef mdlExtensionTable_h
#define mdlExtensionTable_h

// Begin Local Includes

#include <mdlExtension.h>
#include <typTypeTag.h>
#include <cowListString.h>
#include <cowMap.h>

#include <clsUid.h>

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

template <class Value, class Map> class mdlExtensionTable
{
public:
    mdlExtensionTable() {}

    /// Interface:
    inline mdlExtension&       Get(const QString &name);
    inline const mdlExtension& ConstGet(const QString &name) const;

    Value& GetValue(const QString& name){ return map.Get(name);};
    const Value& ConstGetValue(const QString& name) const {return map.ConstGet(name);};

    /// These methods use a prototype table to copy a prototype instance
    /// of the extension if the instance map cannot satisfy the request
    /// for the extension name.

    mdlExtension& Get(const QString &name, const mdlExtensionTable<Value,Map> &prototypeTable);

    const mdlExtension& ConstGet(const QString &name, const mdlExtensionTable<Value,Map> &prototypeTable) const;

    inline void Insert(const QString &name, const mdlExtension &);
    inline void Remove(const QString &name);

    cowListString Keys();

private:
    Map  map;

public:
    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    mdlExtensionTable(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

template <class Value, class Map>
inline mdlExtension &
mdlExtensionTable<Value,Map>::Get(const QString &name)
{
    return map.Get(name).Get();
}

template <class Value, class Map>
inline
const mdlExtension &
mdlExtensionTable<Value,Map>::ConstGet(const QString &name)const
{
    return map.ConstGet(name).ConstGet();
}

template <class Value, class Map>
inline void 
mdlExtensionTable<Value,Map>::Insert(const QString &name, const mdlExtension &ext)
{
    map.Insert(name,ext.Copy());
}

template <class Value, class Map>
inline void 
mdlExtensionTable<Value,Map>::Remove(const QString &name)
{
    map.Remove(name);
}


#define MDLEXTENSIONTABLE2_DECL(TYPE,MAP,NAME)\
typedef mdlExtensionTable<TYPE,MAP> NAME

#define MDLEXTENSIONTABLE_DECL(TYPE,NAME)\
typedef cowMap<QString,TYPE> NAME ## Map;\
MDLEXTENSIONTABLE2_DECL(TYPE, NAME ## Map, NAME)

#define MDLEXTENSIONTABLE2_IMPL(TYPE,MAP,NAME)\
template <> typTypeTag NAME::TypeId(void) { return TYP_TIX_ ## NAME; }\
template class mdlExtensionTable<TYPE,MAP>;\

#define MDLEXTENSIONTABLE_IMPL(TYPE,NAME)\
MDLEXTENSIONTABLE2_IMPL(TYPE, NAME ## Map, NAME)

#endif