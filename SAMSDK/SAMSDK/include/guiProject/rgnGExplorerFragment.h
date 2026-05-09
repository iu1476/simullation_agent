#ifndef rgnGExplorerFragment_h
#define rgnGExplorerFragment_h

// Begin local includes
#include <gfwContainerFragment.h>

// End local includes

// Forward declarations
class rgnGSetRepository;
class rgnGSurfaceRepository;
class QIcon;

//
// Class declaration
//
class rgnGExplorerFragment : public gfwContainerFragment
{
    Q_OBJECT;

public:
    rgnGExplorerFragment(rgnGSetRepository* setsRepository);
    rgnGExplorerFragment(rgnGSurfaceRepository* surfRepository);

    virtual gfwListExplorerObjectInfo getItemInfo(
        qryGDictProxy* proxy,          ///< Proxy to the kernel container.
        const cowListInt& indices,     ///< List with item indices.
        const qryGContext& path        ///< Path to the container.
    );

private:

    QIcon* _redBangIcon;
    bool surfFrag;

};

#endif // ifndef rgnGExplorerFragment_h