// -*- Mode: C++ -*-
#ifndef gfwPropagatingFragment_h
#define gfwPropagatingFragment_h

// Begin Local Includes
#include <gfwContainerFragment.h>


// This class is an explorer fragment for propagating objects.
// GUI will show up with a suppressed icon when they are suppressed.
class gfwPropagatingFragmentBase : public gfwContainerFragment
{
public:
    /// Creates a fragment.
    gfwPropagatingFragmentBase(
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
        uint availModelTypes = mdl_MODEL_TYPES_ALL
    );


    gfwListExplorerObjectInfo getItemInfo(
        qryGDictProxy* proxy,          ///< Proxy to the kernel container.
        const cowListInt& indices,     ///< List with item indices.
        const qryGContext& path        ///< Path to the container.
    );

    void invokeAction(
        QObject* requester,            ///< The object that requested the action.
        uint action,                  ///< Action ID.
        const qryGContext& objectPath, ///< Path to the object that will be edited.
        const gfwExplorerFunctionData& func  ///< Detail about function invocation.
    );

    void switchContext(
        const qryGContext& objectPath  ///< Path to the object that will be edited.
    );

protected:

    // Returns the step appropriate for editing of the object given by objectPath.
    // If the object can be edited in the currentStep, this function should return
    // currentStep. Otherwise, it should return the step in which the object
    // was created. In case of an error, an empty string can be returned.
    virtual QString getStepForEditing(
        const qryGContext& objectPath,
        const QString& currentStep
    ) = 0;

private:

    qryGContext expandContext(const qryGContext& objectPath);
};


template <class Proxy>
class gfwPropagatingFragment : public gfwPropagatingFragmentBase
{
public:

    /// Creates a propagating fragment for an EO container.
    gfwPropagatingFragment(
        const QString& text,
        QIcon* icon,
        const QString& attribute,
        uint options,
        const gfwListExplorerFunctionData mgtFunctions,
        uint defaultAction,
        const gfwListExplorerFunctionData instanceMgtFunctions,
        uint instanceDefaultAction,
        QObject* functionsTarget, uint availModelTypes = mdl_MODEL_TYPES_ALL)
        : gfwPropagatingFragmentBase(text, icon, attribute, options, mgtFunctions,
            defaultAction, instanceMgtFunctions,
            instanceDefaultAction, functionsTarget, availModelTypes)
    {}

protected:

    // Virtual override.
    QString getStepForEditing(const qryGContext& objectPath, const QString& currentStep) {
        return Proxy(objectPath).ConstGet().GetEditableStepName(currentStep);
    }
};

#define GFWPROPAGATING_FRAGMENT_DECL(Proxy, Name) \
    typedef gfwPropagatingFragment<Proxy> Name

#define GFWPROPAGATING_FRAGMENT_IMPL(Proxy, Name) \
    template class gfwPropagatingFragment<Proxy>

#define GFWPROPAGATING_FRAGMENT(Proxy, Name)   \
    GFWPROPAGATING_FRAGMENT_DECL(Proxy, Name); \
    GFWPROPAGATING_FRAGMENT_IMPL(Proxy, Name)

#endif