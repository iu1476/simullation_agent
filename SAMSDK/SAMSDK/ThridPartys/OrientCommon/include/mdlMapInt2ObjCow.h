#ifndef mdlMapInt2ObjCow_h
#define mdlMapInt2ObjCow_h

// Begin local includes
#include <typTypeTag.h>
#include <mdlExtension.h>
#include <mdlRepository.h>
#include <cowIntTable.h>
#include <cowArrayCOW.h>
#include <cowCountedHld.h>
#include <cowCopy.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>

// End local includes


class clsReadVisitor;
class clsWriteVisitor;


template <class ITEM>
class mdlMapInt2ObjCowIT;

template <class ITEM>
class mdlMapInt2ObjCow : public mdlRepository
{
public:
    mdlMapInt2ObjCow();
    ~mdlMapInt2ObjCow();

    // Interface

    bool Remove(int);
    bool Insert(int, const ITEM&);
    bool Insert(int, ITEM*); // adopt insert method
    bool IsMember(int) const;
    bool IsEmpty() const;
    void Clear();
    int Size() const;

    cowIntTable<cowArrayCOW<ITEM, cowVirtual<ITEM> > >& GetMap();
    const cowIntTable<cowArrayCOW<ITEM, cowVirtual<ITEM> > >& ConstGetMap() const;

    ITEM& Get(int);
    const ITEM& ConstGet(int) const;

    virtual mdlExtension* Copy() const;

    // Timestamp
    void UpdateTimeStamp();
    double GetTimeStamp() const { return _timestamp; }

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();


    mdlMapInt2ObjCow(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;
    void NewUid();

    friend class mdlMapInt2ObjCowIT<ITEM>;

private:
    // This method can be moved to the public interface if needed.
    bool Insert(int key,
        const cowArrayCOW<ITEM, cowVirtual<ITEM> >& valCow);

    cowIntTable<cowArrayCOW<ITEM, cowVirtual<ITEM> > > map;
    clsUid m_ClsUid;
    double _timestamp; // container timestamp;
};

// Iterator class to hide the cows

template <class ITEM>
class mdlMapInt2ObjCowIT
{
public:

    mdlMapInt2ObjCowIT(const mdlMapInt2ObjCow<ITEM>&);

    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    int CurrentKey() const { return iter.CurrentKey(); }
    const ITEM& CurrentValue() const { return iter.CurrentValue().ConstGet(); }

private:

    cowIntTableIterator<cowArrayCOW<ITEM, cowVirtual<ITEM> > > iter;
};



#define MDLMAP_INT_2_OBJ_COW_DECL(ITEM,NAME) \
COWINTTABLE_ITER_DECL(ITEM ## COW,NAME ## MAP);\
typedef mdlMapInt2ObjCow<ITEM> NAME;\
typedef mdlMapInt2ObjCowIT<ITEM> NAME ## IT;\

#define MDLMAP_INT_2_OBJ_COW_IMPL(ITEM,NAME) \
template <> typTypeTag \
mdlMapInt2ObjCow<ITEM>::TypeId() { return TYP_TIX_ ## NAME; }\
COWINTTABLE_ITER_IMPL(ITEM ## COW,NAME ## MAP);\
template class mdlMapInt2ObjCow<ITEM>;\
template class mdlMapInt2ObjCowIT<ITEM>;

#define MDL_ATTR_MapInt2ObjCow(MEMBER) AddAttribute(#MEMBER,cls_ObjectT,TYP_TIX_clsMap,cls_ColMapInt2ObjT) 
#define MDL_ATTR_MapInt2ObjCow_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,TYP_TIX_clsMap,cls_ColMapInt2ObjT)

#endif