#ifndef kfdGExplorerFragment_h
#define kfdGExplorerFragment_h

// Begin local includes
#include <gfwContainerFragment.h>

// End local includes

// Forward declarations
class kfdGAnalyticalFieldRepository;
class QIcon;

//
// Class declaration
//
class kfdGExplorerFragment : public gfwContainerFragment
{
    Q_OBJECT;

public:
    kfdGExplorerFragment(kfdGAnalyticalFieldRepository* setsRepository);

    virtual gfwListExplorerObjectInfo getItemInfo(
        qryGDictProxy* proxy,          ///< Proxy to the kernel container.
        const cowListInt& indices,     ///< List with item indices.
        const qryGContext& path        ///< Path to the container.
    );

private:

    QIcon* _redBangIcon;
};

#endif // ifndef kfdGExplorerFragment_h