/* -*- mode: c++ -*- */
#ifndef gfwExplorerFragmentObserver_h
#define gfwExplorerFragmentObserver_h

class gfwExplorerFragment;

// Begin local includes

/// This class provides an interface that other classes may implement in order
/// to receive notifications about changes in the object model schema.
class gfwExplorerFragmentObserver
{
public:

    /// Called when the observed fragment was removed from the schema and
    /// is being deleted.
    virtual void fragmentDeleted(
        gfwExplorerFragment* fragment  ///< Fragment that will be deleted.
    ) = 0;

    /// Called when a new child has been added to the observed fragment.
    virtual void childFragmentAdded(
        gfwExplorerFragment* parentFragment,  ///< Observed parent fragment.
        gfwExplorerFragment* childFragment    ///< Child fragment that has been added.
    ) = 0;

    /// Called when this object and its children appearance needs refreshing
    virtual void refreshRequired(
        gfwExplorerFragment* fragment  ///< Parent fragment.
    ) = 0;

    /// Called when the primary module changed for the observed fragment.
    virtual void primaryModuleChanged(
        gfwExplorerFragment* fragment  ///< Fragment.
    ) = 0;
};

#endif