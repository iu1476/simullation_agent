/* -*- mode: c++ -*- */
#ifndef gfwContainerFragment_h
#define gfwContainerFragment_h

// Begin local includes
#include <SQTGAPI.h>
#include <gfwExplorerFragment.h>

// Forward declarations
class qryGDictProxy;

///////////////////////////////////////////////////////////////////////////////
// Container fragment options
enum gfwContainerFragmentOptions
{
    FRAGMENT_NO_DELTA_QUERY     = 0x0010,
    FRAGMENT_NO_GROUPING        = 0x0020,
    FRAGMENT_INCLUSIVE_QUERY    = 0x0040
};

class SQTGAPI gfwContainerFragment : public gfwExplorerFragment
{
    Q_OBJECT
public:
    /// Creates a fragment for container objects, such as mdb.models or session.xyPlots.
    gfwContainerFragment(
        const QString &text,                   ///< Text shown in the tree for this fragment.
        QIcon *icon,                           ///< Icon shown before text in the tree.
        const QString &attribute,              ///< Name of the associated attribute
                                                ///< in the object model scheme.
        uint options,                         ///< Explorer fragment options.
        const gfwListExplorerFunctionData &mgtFunctions,   ///< Management functions for the fragment.
        uint defaultAction,                   ///< Default management function for the fragment.
        const gfwListExplorerFunctionData &instanceMgtFunctions, ///< Management functions for fragment instances.
        uint instanceDefaultAction,           ///< Default management function for fragment instances.
        QObject* functionsTarget,               ///< Target for management functions.
        uint availableModelTypes = mdl_MODEL_TYPES_ALL // model types where this branch appears (see above)
        );

    // Support of the Visitor pattern.
    void accept( gfwExplorerFragmentVisitor *visitor );

    /// Returns the fragment's instance management functions, which do require
    /// a particular instance to operate on, such as "Edit".
    const gfwListExplorerFunctionData &getInstanceManagementFunctions() const;

    /// Returns the ID of the default management function associated with
    /// this fragment instances.
    uint getInstanceDefaultAction() const;

    /// Returns the ID of the instance function bound to the hot key code.
    /*todo
    uint getInstanceHotKeyAction( FXHotKey code ) const;
    */
    /// Returns true if this fragment groups children when their number
    /// exceeds a given threshold.
    bool groupChildren() const;

    /// Returns true if delta queries are supported by this fragment.
    bool supportsDeltaQuery() const;

    ///////////////////////////////////////////////////////////////////////////
    // Methods for supplying child information

    /// Creates a proxy for the given context..
    virtual qryGDictProxy *getProxy(
        const qryGContext &context     ///< Path to the container.
        );

    /// Releases the proxy.
    virtual void releaseProxy(
        qryGDictProxy *proxy           ///< Proxy to the kernel container.
        );

    /// Returns a list of structures with information for items contained in the proxy
    /// at given indices. If the index list is empty, returns info for all items.
    virtual gfwListExplorerObjectInfo getItemInfo(
        qryGDictProxy *proxy,          ///< Proxy to the kernel container.
        const cowListInt &indices,     ///< List with item indices.
        const qryGContext &path        ///< Path to the container.
        );

protected:

    /// Protected destructor - use the destroy() function instead.
    ~gfwContainerFragment();

private:

    gfwListExplorerFunctionData m_instanceFunctions; // 232, 58
    uint m_instanceDefaultAction; // 272, 68
};

#endif
