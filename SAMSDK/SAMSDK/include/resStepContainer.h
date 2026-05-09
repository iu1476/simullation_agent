/* -*- mode: c++ -*- */
#ifndef resStepContainer_h
#define resStepContainer_h

// Begin local includes
#include <resStep.h>
#include <clsMap2Obj.h>
#include <cowCOW.h>
#include <clsxpListString.h>

#include <clsUid.h>
#include <clsIntCOW.h>

CLSMAP2OBJ_ITER_DECL(QString, resStep, resStepMap);

#define CLS_ATTR_resStepMap(MEMBER) CLS_ATTR_MAPSTRING2OBJ(MEMBER,resStepMap)
#define CLS_ATTR_resStepMap_I(MEMBER) CLS_ATTR_MAPSTRING2OBJ_I(MEMBER,resStepMap)

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class resStepContainer
{
    friend class resStepContainerIT;
public:
    resStepContainer();
    ~resStepContainer();

    //     bool Remove( const QString& );
    bool InsertAfter(const QString&, const QString&, const resStep&);
    bool IsMember(const QString&) const;
    bool IsEmpty() const;
    //     void Clear();
    int Size() const;

    resStep& Get(const QString&);
    const resStep& ConstGet(const QString&) const;

    void Append(const QString&, const resStep&);

    cowListString Keys() const { return order; }

    bool  Snap() const { return  map.Snap(); }

public: // Database interface
    resStepContainer(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    void Flush() const { map.Flush(); }
    void Release(const QString& key) const { map.Release(key); }
    void Release() const { map.Release(); }

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    clsxpListString order; // 8
    resStepMap map; // 48
    clsUid m_ClsUid; 
};

COWCOW_DECL(resStepContainer);


// Iterator
class resStepContainerIT
{
public:
    resStepContainerIT(const resStepContainer& stepcont);

    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() { return iter.IsDone(); }
    QString CurrentKey() const { return iter.CurrentItem(); }
    const resStep& CurrentValue() const { return steps.ConstGet(iter.CurrentItem()); }

private:
    const resStepMap& steps;
    cowListStringIT iter;
};

#endif // #ifndef resStepContainer_h