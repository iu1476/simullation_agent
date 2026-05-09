// -*- Mode: C++ -*-
#ifndef ubiAssemblyExplorerFragment_h
#define ubiAssemblyExplorerFragment_h

// Begin Local Includes

#include <cowMapString2Int.h>
#include <gfwSingletonFragment.h>


class ubiAssemblyExplorerFragment : public gfwSingletonFragment
{
    Q_OBJECT
public:

    /* todo
    // Messages coming from the context menu
    int onCmdLockUnlock(FXObject*,FXSelector,void* ptr);
    int onCmdLock(FXObject*,FXSelector,void* ptr);
    int onCmdUnlock(FXObject*,FXSelector,void* ptr);
    int onUpdLock(FXObject*,FXSelector,void* ptr);
    int onUpdUnlock(FXObject*,FXSelector,void* ptr);
    */

public:
    ubiAssemblyExplorerFragment();

    // Virtual overrides
    bool isCurrentDisplayedObject(const qryGContext& path) const;

    qryGProxy* getProxy(const qryGContext& path);
    gfwSingletonInfo getInfo(qryGProxy* proxy, const qryGContext& path);

protected:
    ~ubiAssemblyExplorerFragment();

    void invokeAction(QObject* requester,
        uint action,
        const qryGContext& objectPath,
        const gfwExplorerFunctionData& func
    );


    bool extractArguments(QObject* sender, QString* modelName, bool* locked);
    QString composeCommand(const QString& modelName, const QString& method) const;

}; // Class ubiAssemblyExplorerFragment

#endif // ubiAssemblyExplorerFragment_h 
