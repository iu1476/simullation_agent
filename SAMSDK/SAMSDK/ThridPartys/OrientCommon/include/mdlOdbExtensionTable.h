/* -*- mode: c++ -*- */
#ifndef mdlOdbExtensionTable_h
#define mdlOdbExtensionTable_h

// Begin Local Includes
#include <mdlExtension.h>
#include <typTypeTag.h>
#include <QString>
#include <cowListString.h>
#include <clsxcMap.h>
#include <clsUid.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

template <class Value>
class mdlOdbExtensionTable
{
public:
    mdlOdbExtensionTable() {}

    /// Interface:
    inline mdlExtension& Get(const QString& name);
    inline const mdlExtension& ConstGet(const QString& name) const;

    Value& GetValue(const QString& name) { return map.Get(name).Get(); };
    const Value& ConstGetValue(const QString& name) const { return map.ConstGet(name).ConstGet(); };

    /// These methods use a prototype table to copy a prototype instance
    /// of the extension if the instance map cannot satisfy the request
    /// for the extension name.

    mdlExtension& Get(const QString& name,
        const mdlOdbExtensionTable<Value>& prototypeTable);

    const mdlExtension& ConstGet(const QString& name,
        const mdlOdbExtensionTable<Value>& prototypeTable) const;

    inline void Insert(const QString& name, const mdlExtension&);
    inline void Remove(const QString& name);

    cowListString Keys();

    static void* Ctor(clsReadVisitor& rv);
    mdlOdbExtensionTable(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsxcMap<QString, cowArrayCOW<Value, cowVirtual<Value> >, Value >  map;
    clsUid m_ClsUid;

public:
    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
};

template <class Value>
inline mdlExtension& mdlOdbExtensionTable<Value>::Get(const QString& name)
{
    return map.Get(name).Get();
}

template <class Value>
inline const mdlExtension& mdlOdbExtensionTable<Value>::ConstGet(const QString& name)const
{
    return map.ConstGet(name).ConstGet();
}

template <class Value>
inline void mdlOdbExtensionTable<Value>::Insert(const QString& name, const mdlExtension& ext)
{
    cowArrayCOW<Value, cowVirtual<Value> > obj(ext.Copy());
    map.Insert(name, obj);
}

template <class Value>
inline void mdlOdbExtensionTable<Value>::Remove(const QString& name)
{
    map.Remove(name);
}


#define MDLODBEXTENSIONTABLE_DECL(TYPE,NAME)\
typedef mdlOdbExtensionTable<TYPE> NAME;

#define MDLODBEXTENSIONTABLE_IMPL(TYPE,NAME)\
template <> typTypeTag NAME::TypeId(void) { return TYP_TIX_ ## NAME; }\
template class mdlOdbExtensionTable<TYPE>;

#define MDLODBEXTENSIONTABLE_TT(NAME)\
    {\
        typ_Phase0TT,\
        typNONE,\
        #NAME\
    }

#endif
