/* -*- mode: c++ -*- */
#ifndef gfwSingletonFragment_h
#define gfwSingletonFragment_h

// Begin local includes
#include <gfwExplorerFragment.h>

class qryGProxy;
class qryGContext;

class gfwSingletonFragment : public gfwExplorerFragment
{
    Q_OBJECT
public:

    /// Creates the Root-Of-All fragment.
    gfwSingletonFragment();

    /// Creates a fragment for singleton objects with management functions.
    gfwSingletonFragment(
        const QString& text,                   ///< Text shown in the tree for this fragment.
        QIcon* icon,                           ///< Icon shown before text in the tree.
        const QString& attribute,              ///< Name of the associated attribute
                                                ///< in the object model scheme.
        uint options,                         ///< Explorer fragment options.
        const gfwListExplorerFunctionData& mgtFunctions,   ///< Management functions for the fragment.
        uint defaultAction,                   ///< Default management function for the fragment.
        QObject* functionsTarget,               ///< Target for management functions.
        uint availableModelTypes = mdl_MODEL_TYPES_ALL // model types where this branch appears (see above)
    );

    /// Creates a fragment for singletons without management functions.
    gfwSingletonFragment(
        const QString& text,                   ///< Text shown in the tree for this fragment.
        QIcon* icon,                           ///< Icon shown before text in the tree.
        const QString& attribute,              ///< Name of the associated attribute
                                                ///< in the object model scheme.
        uint options,                          ///< Explorer fragment options.
        uint availableModelTypes = mdl_MODEL_TYPES_ALL // model types where this branch appears (see above)
    );

public:

    // Support of the Visitor pattern.
    void accept(gfwExplorerFragmentVisitor* visitor);


    ///////////////////////////////////////////////////////////////////////////
    // Methods for supplying information about this object

    /// Creates a proxy for the given context. Returns NULL for
    /// fragments that have appearance that does not change in time.
    virtual qryGProxy* getProxy(
        const qryGContext& context     ///< Path to the singleton.
    );

    /// Releases the proxy.
    virtual void releaseProxy(
        qryGProxy* proxy               ///< Proxy to the singleton.
    );

    /// Returns item info for the singleton.
    virtual gfwSingletonInfo getInfo(
        qryGProxy* proxy,              ///< Proxy to the singleton.
        const qryGContext& path        ///< Path to the singleton.
    );

protected:

    /// Protected destructor - use the destroy() function instead.
    ~gfwSingletonFragment();

};

#endif