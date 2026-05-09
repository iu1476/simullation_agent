#ifndef mdlMapString2ObjCow_h
#define mdlMapString2ObjCow_h

// Begin local includes
#include <typTypeTag.h>
#include <mdlExtension.h>
#include <mdlRepository.h>
#include <QString>
#include <clsxcBtree.h>
#include <cowList.h>
#include <cowArrayCOW.h>
#include <cowCountedHld.h>
#include <cowCopy.h>
#include <cowBtreeUtils.h>
#include <cowListString.h>
#include <cowBtreeStringUint.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

template <class T> class mdlMapString2ObjCowIT;
template <class T> class clsAbsTypeAdapter;
template <class T> class clsTypeAdapter;

template <class T> class mdlMapString2ObjCowIT;

template <class ITEM>
class mdlMapString2ObjCow : public mdlRepository
{
public:
    mdlMapString2ObjCow();
    mdlMapString2ObjCow(const QString& _path);
    ~mdlMapString2ObjCow();

    // Interface

    bool Remove(const QString&);
    bool Insert(const QString&, const ITEM&);
    bool Insert(const QString&, ITEM*); // adopt insert method
    bool IsMember(const QString&) const;
    bool IsEmpty() const;
    void Clear();
    int Size() const;

    clsxcBtree<QString, cowArrayCOW<ITEM, cowVirtual<ITEM> >, ITEM >& GetMap();
    const clsxcBtree<QString, cowArrayCOW<ITEM, cowVirtual<ITEM> >, ITEM >& ConstGetMap() const;

    ITEM& Get(const QString&);
    const ITEM& ConstGet(const QString&) const;

    cowList<QString> Keys() const;

    virtual mdlExtension* Copy() const;

    // Timestamp
    void UpdateTimeStamp(const QString& aa);
    double GetTimeStamp() const { return _timestamp; }
    void ResetDeltaList() { deltaTree.Clear(); }
    cowListString DeltaList();

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    // Used to read/write as a plain Map collection
    mdlMapString2ObjCow(const clsReadVisitor& rv, bool wrapped);
    void DBWrite(const clsWriteVisitor& wv, bool wrapped) const;
    void NewUid();

    // Regular persistence
public:
    static void InitializeMetadata(clsClassRegistrar& reg);

protected:
    // MapString2ObjCow should only be loaded as an object through the base class.
    mdlMapString2ObjCow(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;
    friend class clsAbsTypeAdapter<mdlMapString2ObjCow<ITEM> >; // for DBWrite
    friend class clsTypeAdapter<mdlMapString2ObjCow<ITEM> >;    // for constructor

private:

    static const char* DBClassName();

    // This method can be moved to the public interface if needed.
    bool Insert(const QString& key, const cowArrayCOW<ITEM, cowVirtual<ITEM> >& valCow);

    clsxcBtree<QString, cowArrayCOW<ITEM, cowVirtual<ITEM> >, ITEM > map;
    clsUid m_ClsUid;
    mutable bool recalcKeys;
    mutable cowList<QString> keys;

    double _timestamp; // container timestamp;
    cowBtreeStringUint deltaTree; // List of stale objects
    QString clientPath;
};

// Iterator class to hide the cows

template <class ITEM>
class mdlMapString2ObjCowIT
{
public:

    mdlMapString2ObjCowIT(const mdlMapString2ObjCow<ITEM>& m)
        : iter(m.ConstGetMap()) {}

    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    const QString& CurrentKey() const { return iter.CurrentKey(); }
    const ITEM& CurrentValue() const { return iter.CurrentValue().ConstGet(); }

private:

    cowBtreeIterator<QString, cowArrayCOW<ITEM, cowVirtual<ITEM> > >  iter;
};


#define MDLMAP_STRING_2_OBJ_COW_DECL(ITEM,NAME)                \
    CLSxcBTREE_DECL(QString,ITEM ## COW,ITEM,NAME ## MAP);  \
    COWLIST_ITER_DECL(ITEM ## COW,NAME ## COWLIST);            \
    typedef mdlMapString2ObjCow<ITEM> NAME;                    \
    typedef mdlMapString2ObjCowIT<ITEM> NAME ## IT;

#define MDLMAP_STRING_2_OBJ_COW_IMPL(ITEM,NAME) \
    template <> typTypeTag                                             \
    mdlMapString2ObjCow<ITEM>::TypeId() { return TYP_TIX_ ## NAME; }   \
    template <> const char *                                            \
    mdlMapString2ObjCow<ITEM>::DBClassName() { return #NAME; }         \
    COWLIST_ITER_IMPL(ITEM ## COW,NAME ## COWLIST);                    \
    CLSxcBTREE_IMPL(QString,ITEM ## COW,ITEM,NAME ## MAP);          \
    COWBTREEUTILS_IMPL(QString,ITEM ## COW);                        \
    template class mdlMapString2ObjCow<ITEM>;                          \
    template class mdlMapString2ObjCowIT<ITEM>;                     \
    template class clsAbsTypeAdapter<NAME>;                            \
    template class clsTypeAdapter<NAME>


#define MDL_ATTR_MapString2ObjCow(MEMBER) AddAttribute(#MEMBER,cls_ObjectT,TYP_TIX_clsMap,cls_ColMapString2ObjT)
#define MDL_ATTR_MapString2ObjCow_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,TYP_TIX_clsMap,cls_ColMapString2ObjT)

#endif