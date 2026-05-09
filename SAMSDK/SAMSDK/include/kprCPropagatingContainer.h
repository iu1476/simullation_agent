/*   -*- mode: c++ -*-   */
#ifndef kprCPropagatingContainer_h
#define kprCPropagatingContainer_h
// Includes

// Begin local includes
#include <kprCStepNameProcedurePair.h>
#include <mdlRepository.h>
#include <clsxcMap.h>
#include <cowListString.h>
#include <typTypeTag.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

#include <rgnCRegionList.h>
#include <clsUid.h>

// Definition

template <class PropagatingEO>
class kprCPropagatingContainer : public mdlRepository
{
    typedef cowArrayCOW<PropagatingEO, cowVirtual<PropagatingEO> > PropagatingEOCOW;
public:

    kprCPropagatingContainer();
    ~kprCPropagatingContainer();

    bool Remove(const QString&);
    bool Insert(const QString&, const PropagatingEO&);
    bool IsMember(const QString&) const;
    bool IsEmpty() const;
    void Clear();
    cowListString Keys() const;

    int Size() const;
    int UnsuppressedSize() const;

    // ForcedInsert is Insert without an AssertValid check.  This 
    // functionality exists only to allow step replacement to convert
    // std/xpl contact interactions.  This can be eliminated once 
    // contact interactions are unified
    //
    bool ForcedInsert(const QString&, const PropagatingEO&);

    rgnCRegionList DanglingRegions(const rgnCRegionList& regions) const;
    rgnCRegionList DanglingRegions();

    // List of EO's removed during step replacement
    cowListString  InvalidKeys() { return invalidKeys; }

    PropagatingEO& Get(const QString&);
    const PropagatingEO& ConstGet(const QString&) const;

    virtual mdlExtension* Copy() const;

    // Must write function to fixup container when steps change

    void UpdateSteps(const kprCStepNameProcedurePairList&,
        const QString&,
        bool suppress);
    void ClearStep(const QString& stepName);
    void ClearSteps();

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    kprCPropagatingContainer(const clsReadVisitor& rv, bool wrapped = false);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    virtual void DBWrite(const clsWriteVisitor& wv, bool wrapped) const { DBWrite(wv); }
    static void InitializeMetadata(clsClassRegistrar& reg);
    void NewUid();

    // Timestamp
    void UpdateTimeStamp(const QString& aa);
    double GetTimeStamp() const { return _timestamp; }
    void ResetDeltaList() { deltaList.Clear(); }
    cowListString DeltaList() { return deltaList; }

private:

    // Must write functions to fixup container when steps change

    void InsertStep(const kprCStepNameProcedurePairList&);
    void RemoveStep(const kprCStepNameProcedurePairList&);
    void RenameStep(const kprCStepNameProcedurePairList&);
    void ReplaceStep(const kprCStepNameProcedurePairList&);
    void SuppressResumeStep(const kprCStepNameProcedurePairList&,
        const QString& suppressResumeStepName,
        bool suppressStep);

    kprCStepNameProcedurePairList procedures; // 24, 0
    clsxcMap<QString, PropagatingEOCOW, PropagatingEO> map; // 72, 

    rgnCRegionList danglingRegions;  //Temp variable to clean up dangling regions, 104
    clsUid m_ClsUid;  // 144

    double _timestamp; // container timestamp; 152,
    cowListString deltaList; // List of objects with stale glyphs 160
    cowListString invalidKeys; // 192
};

// Iterator class

template <class PropagatingEO>
class kprCPropagatingContainerIT
{
public:

    kprCPropagatingContainerIT(
        const kprCPropagatingContainer<PropagatingEO>& c) :
        iter(c.Keys()), map(c) {}

    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    const QString& CurrentKey() const
    {
        return iter.CurrentItem();
    }
    const PropagatingEO& CurrentValue() const
    {
        return map.ConstGet(iter.CurrentItem());
    }

private:

    cowListStringIT iter;
    const kprCPropagatingContainer<PropagatingEO> map;

};

// Macros for instantiation of the Repositories

#define KPRCPROPAGATING_CONTAINER_DECL(TYPE,NAME) \
CLSxcMAP_ITER_DECL(QString,TYPE ## COW,TYPE ,TYPE ## MAP);\
typedef kprCPropagatingContainer<TYPE> NAME;\
typedef kprCPropagatingContainerIT<TYPE> NAME ## IT;

#define KPRCPROPAGATING_CONTAINER_IMPL(TYPE,NAME) \
template <> typTypeTag \
kprCPropagatingContainer<TYPE>::TypeId()\
{\
    return TYP_TIX_ ## NAME;\
}\
CLSxcMAP_ITER_IMPL(QString,TYPE ## COW,TYPE ,TYPE ## MAP);\
template class kprCPropagatingContainer<TYPE>;\
template class kprCPropagatingContainerIT<TYPE>;\

#define KPRC_PROPAGATING_CONTAINER_TT(NAME) \
    {\
        typ_Phase0TT,\
        TYP_TIX_mdlRepository,\
        #NAME\
    },

#endif /* kprCPropagatingContainer_h */
