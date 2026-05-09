#ifndef mdlMapInt2Obj_h
#define mdlMapInt2Obj_h

// Begin local includes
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
class mdlMapInt2ObjIT;

template <class ITEM>
class mdlMapInt2Obj
{
public:
    mdlMapInt2Obj();
    ~mdlMapInt2Obj();

    // Interface
    bool Remove(const int&);
    bool Insert(const int&, const ITEM&);
    bool Insert(const int&, ITEM*);
    bool IsMember(const int&) const;
    bool IsEmpty() const;
    void Clear();
    int Size() const;

    ITEM& Get(const int&);
    const ITEM& ConstGet(const int&) const;

    cowList<int> Keys() const;

    cowMap<int, cowArrayCOW<ITEM, cowVirtual<ITEM> > >& GetMap();
    const cowMap<int, cowArrayCOW<ITEM, cowVirtual<ITEM> > >& ConstGetMap() const;

    mdlMapInt2Obj(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;

    friend class mdlMapInt2ObjIT<ITEM>;

private:
    cowMap<int, cowArrayCOW<ITEM, cowVirtual<ITEM> > > map;
    clsUid m_ClsUid;
    mutable bool recalcKeys;
    mutable cowList<int> keys;
};

template <class ITEM>
class mdlMapInt2ObjIT
{
public:
    mdlMapInt2ObjIT(const mdlMapInt2Obj<ITEM>&);
    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    const int& CurrentKey() const { return iter.CurrentItem(); }
    const ITEM& CurrentValue() const { return m.ConstGet(iter.CurrentItem()); }
private:
    const mdlMapInt2Obj<ITEM> m;
    cowListIter<int> iter;
};

// Macros for instantiation
#define MDLMAP_INT_2_OBJ_DECL(ITEM,NAME) \
COWMAP_ITER_DECL(int,ITEM ## COW,NAME ## MAP);\
COWLIST_ITER_DECL(ITEM ## COW, NAME ## COWLIST);\
typedef mdlMapInt2Obj<ITEM> NAME;\
typedef mdlMapInt2ObjIT<ITEM> NAME ## IT;

#define MDLMAP_INT_2_OBJ_IMPL(ITEM,NAME) \
COWLIST_ITER_IMPL(ITEM ## COW,NAME ## COWLIST);\
COWMAP_ITER_IMPL(int,ITEM ## COW,NAME ## MAP);\
COWMAPUTILS_IMPL(int,ITEM ## COW);\
template class mdlMapInt2Obj<ITEM>;\
template class mdlMapInt2ObjIT<ITEM>;

#define MDL_ATTR_MapInt2Obj(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, cls_ColMapInt2ObjT) 
#define MDL_ATTR_MapInt2Obj_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, cls_ColMapInt2ObjT)

#endif