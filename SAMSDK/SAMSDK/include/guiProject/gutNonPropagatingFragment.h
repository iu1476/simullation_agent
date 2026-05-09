// -*- Mode: C++ -*-
#ifndef gutNonPropagatingFragment_h
#define gutNonPropagatingFragment_h

// Begin Local Includes
#include <SVAGMODGAPI.h>
#include <gfwContainerFragment.h>

// This class is an explorer fragment for propagating objects.
// GUI will show up with a suppressed icon when they are suppressed.
class SVAGMODGAPI gutNonPropagatingFragment : public gfwContainerFragment
{
    Q_OBJECT
public:
    /// Creates a fragment.
    gutNonPropagatingFragment(
        const QString& text,                   ///< Text shown in the tree for this fragment.
        QIcon* icon,                           ///< Icon shown before text in the tree.
        const QString& attribute,              ///< Name of the associated attribute
        ///< in the object model scheme.
        uint options,                         ///< Explorer fragment options.
        const gfwListExplorerFunctionData mgtFunctions,   ///< Management functions for the fragment.
        uint defaultAction,                   ///< Default management function for the fragment.
        const gfwListExplorerFunctionData instanceMgtFunctions, ///< Management functions for fragment instances.
        uint instanceDefaultAction,           ///< Default management function for fragment instances.
        QObject* functionsTarget,               ///< Target for management functions.
        uint availableModelTypes = mdl_MODEL_TYPES_ALL // model types where this branch appears
    );


    gfwListExplorerObjectInfo getItemInfo(
        qryGDictProxy* proxy,          ///< Proxy to the kernel container.
        const cowListInt& indices,     ///< List with item indices.
        const qryGContext& path        ///< Path to the container.
    );
};

#endif