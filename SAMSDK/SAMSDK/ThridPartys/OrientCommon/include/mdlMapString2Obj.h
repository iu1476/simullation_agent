#ifndef mdlMapString2Obj_h
#define mdlMapString2Obj_h

// Begin local includes
#include <QString>
#include <cowArrayCOW.h>
#include <cowMap.h>
#include <cowList.h>
#include <cowMapUtils.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

template <class ITEM>
class mdlMapString2ObjIT;

template <class ITEM>
class mdlMapString2Obj
{
public:
    mdlMapString2Obj();
    ~mdlMapString2Obj();

    // Interface
    bool Remove(const QString&);
    bool Insert(const QString&, const ITEM&);
    bool Insert(const QString&, ITEM*);
    bool IsMember(const QString&) const;
    bool IsEmpty() const;
    void Clear();
    int Size() const;

    ITEM& Get(const QString&);
    const ITEM& ConstGet(const QString&) const;

    cowList<QString> Keys() const;

    cowMap<QString, cowArrayCOW<ITEM, cowVirtual<ITEM> > >& GetMap();
    const cowMap<QString, cowArrayCOW<ITEM, cowVirtual<ITEM> > >& ConstGetMap() const;

    mdlMapString2Obj(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;

    friend class mdlMapString2ObjIT<ITEM>;

private:
    cowMap<QString, cowArrayCOW<ITEM, cowVirtual<ITEM> > > map;
    clsUid m_ClsUid;
    mutable bool recalcKeys;
    mutable cowList<QString> keys;
};

template <class ITEM>
class mdlMapString2ObjIT
{
public:
    mdlMapString2ObjIT(const mdlMapString2Obj<ITEM>&);
    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    const QString& CurrentKey() const { return iter.CurrentItem(); }
    const ITEM& CurrentValue() const { return m.ConstGet(iter.CurrentItem()); }
private:
    const mdlMapString2Obj<ITEM> m;
    cowListIter<QString> iter;
};

// Macros for instantiation
#define MDLMAP_STRING_2_OBJ_DECL(ITEM,NAME) \
COWMAP_ITER_DECL(QString,ITEM ## COW,NAME ## MAP);\
COWLIST_ITER_DECL(ITEM ## COW, NAME ## COWLIST);\
typedef mdlMapString2Obj<ITEM> NAME;\
typedef mdlMapString2ObjIT<ITEM> NAME ## IT;

#define MDLMAP_STRING_2_OBJ_IMPL(ITEM,NAME) \
COWLIST_ITER_IMPL(ITEM ## COW,NAME ## COWLIST);\
COWMAP_ITER_IMPL(QString,ITEM ## COW,NAME ## MAP);\
COWMAPUTILS_IMPL(QString,ITEM ## COW);\
template class mdlMapString2Obj<ITEM>;\
template class mdlMapString2ObjIT<ITEM>;

#define MDL_ATTR_MapString2Obj(MEMBER) AddAttribute(#MEMBER,cls_ObjectT,TYP_TIX_clsMap,cls_ColMapString2ObjT) 
#define MDL_ATTR_MapString2Obj_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,TYP_TIX_clsMap,cls_ColMapString2ObjT)

#endif