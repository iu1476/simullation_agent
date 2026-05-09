/* -*- mode: c++ -*- */
#ifndef mmgGTreeMethodImpl_h
#define mmgGTreeMethodImpl_h

//
// Begin Local Includes
//
#include <modCTreeMethodImpl.h>
#include <mmgGTreeDelegator.h>
#include <omiSingleton.h>

//
// Forward Declarations
//

class QObject;
class QTreeWidget;
class modCStepStateInfo;
class mdmCMouseInfo;
class mmgGTreeDelegator;

//
// Class definition
//

class mmgGTreeMethodImpl : public modCTreeMethodImpl
{
public:
    mmgGTreeMethodImpl(
        const QString& treeAlias,
        const cowListString& patterns
    );

    ~mmgGTreeMethodImpl();

    //
    // Standard methods
    //
    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // External interface to the method implementation.
    //
    virtual void ExternalDone(const modCStepStateInfo*);
    virtual void ExternalValueChanged(const modCStepStateInfo*);
    virtual void ExternalDirectManipulation(const mdmCMouseInfo*);

    int onSelTree(QObject*);
    int onCmdTree(QObject*);

    static void RegisterTree(const QString& name, QTreeWidget* tree);
    static void UnregisterTree(const QString& name);

    class Registry : public omiSingleton<Registry> 
    {
        friend class omiSingleton<Registry>;
        friend class  mmgGTreeMethodImpl;
        Registry() {}
        mmgGTreeDelegatorMap tdmap;
    };

private:
    bool isSuspended;
    bool resentMB2;
    bool selectionChanged;
    modCListPath splitPatterns;
    QObject* msgReceiver;
    mmgGTreeDelegator* delegator;

    static void DoneProc(void*, void*);
    static mmgGTreeDelegatorMap& tree_registry() { return Registry::Instance().tdmap; }
};

#endif  // #ifdef mmgGTreeMethodImpl_h