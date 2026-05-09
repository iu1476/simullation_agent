/* -*- mode: c++ -*- */
#ifndef prtGExplorerFragment_h
#define prtGExplorerFragment_h


// Begin local includes

#include <gfwContainerFragment.h>
#include <prtGPartRepository.h>
#include <cowListInt.h>
#include <gfwExplorerItem.h>

// Forward declarations
class QIcon;
class qryGDictProxy;
class qryGContext;
class sesGCurrentViewProxy;

// Feature's GUI doesn't have a repository class to act as the target of the tree 
// commands, so this class does it.
class prtGExplorerFragment : public gfwContainerFragment
{

    Q_OBJECT

public:
    /// Constructor.
    prtGExplorerFragment(gfwRepository& partRepository);

    /*todo
    // Messages coming from the context menu
    int onUpdateMenu(QObject*, uint, void* ptr);
    int onEdit(QObject*, uint, void* ptr);
    */
    virtual gfwListExplorerObjectInfo getItemInfo(
        qryGDictProxy* proxy,          ///< Proxy to the kernel container.
        const cowListInt& indices,     ///< List with item indices.
        const qryGContext& path        ///< Path to the container.
    );

    // Override to handle ID_MAKE_CURRENT specially.
    void invokeAction(
        QObject* requester,            ///< The object that requested the action.
        uint action,                  ///< Action ID.
        const qryGContext& objectPath, ///< Path to the object that will be edited.
        const gfwExplorerFunctionData& func  ///< Detail about function invocation.
    );

    // Override to return true if appropriate.
    bool isCurrentDisplayedObject(const qryGContext& path) const;

protected:

    /// Destructor.
    ~prtGExplorerFragment();

private:

    void viewChanged();
    static void viewCB(void* self, bool ok);

    QIcon *lockedIcon, *invalidIcon, *invalidIgnoredIcon;
    QIcon *locked_invalidIcon, *locked_invalidIgnoredIcon;
    QIcon *linkedIcon, *linkedFailedIcon;

    sesGCurrentViewProxy* viewProxy; // 336, 42
    QString lastObjectToDisplay; // 344, 43; 352, 44
};


#endif   // #ifdef prtGExplorerFragment_h