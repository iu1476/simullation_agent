/* -*- mode: c++ -*- */
#ifndef ftsGFeatureToolsetGui_h
#define ftsGFeatureToolsetGui_h

//
// Begin Local Includes
//

#include <SAMToolsetGui.h>
#include <omiSingleton.h>

#include <mmgGRemoteModeInstaller.h>
#include <cowListInt.h>

//
// Forward declarations
//
class SAMMenu;

class ftsGEditAttPtsBet2PtsForm;
class ftsGEditAttPtsOffsetEdgeForm;
class ftsGEditAttLinesForm;
class ftsGFeatureOptionsForm;
class ftsGFeatModifyForm;
class ftsGFeatListForm;
class ftsGRegenFailForm;
class ftsGExplorerFragment;
class ftsGSketchExplorerFragment;
class gfwExplorerFragment;
class gtkGFeatListProxy;
class gfwRenameForm;
class gfwRepository;

//
// Class definition
//

class ftsGFeatureToolsetGui
    :   public SAMToolsetGui,
        public omiSingleton<ftsGFeatureToolsetGui>
{

    // Friend class:

    friend class omiSingleton<ftsGFeatureToolsetGui>;

public:

    // Destructor
    ~ftsGFeatureToolsetGui();


    /// Creates the toolset's menu items.
    void createMenuItems();

    /// Creates the toolset's toolbox items.
    void createToolboxItems();

    /// Creates model tree branches under the parts branch. Adds the
    /// current module as capable of editing part features, optionally
    /// sets the current module as the primary module for editing part
    /// features. This function may be called many times.
    void createPartBranches(const QString& moduleName, bool primary = false);

    /// Creates model tree branches under the root assembly branch. Adds the
    /// current module as capable of editing assembly features, optionally
    /// sets the current module as the primary module for editing assembly
    /// features. This function may be called many times.
    void createAssemblyBranches(const QString& moduleName, bool primary = false);

    /// Returns the explorer fragment for part instances. Since all assembly
    /// feature fragments have the same path, we need some other way to extract
    /// the instances branch for the purpose of adding children to it.
    gfwExplorerFragment* getInstancesFragment() const;

    /// Activates the toolset (if there is no mode factory, then this method
    /// need not be redefined).
    virtual void activate();

    /// Deactivates the toolset (if there is no mode factory, then this method
    /// need not be redefined).
    virtual void deactivate();

    gfwRenameForm* RenameForm() { return renameForm; }

    ftsGFeatureOptionsForm* OptionsForm() { return featureOptionsForm; }

private:

    ftsGFeatureToolsetGui();			// Constructor

    SAMMenu* parent;
    /*todo
    FXPopup     *pupEditRegen;
    FXPopup     *pupSupRes;
    */
    mmgGRemoteModeInstaller       FeatureInfoModeInstaller;
    mmgGRemoteModeInstaller       FeatureRegenModeInstaller;
    mmgGRemoteModeInstaller       FeatureSuppModeInstaller;
    mmgGRemoteModeInstaller       FeatureResumeModeInstaller;
    mmgGRemoteModeInstaller       FeatureDeleteModeInstaller;
    mmgGRemoteModeInstaller       FeatureModifyModeInstaller;

    ftsGFeatureOptionsForm* featureOptionsForm;
    ftsGFeatModifyForm* modifyForm;
    ftsGFeatListForm* listForm;
    ftsGRegenFailForm* failForm;
    ftsGEditAttPtsBet2PtsForm* m_pEditAttPtsBet2PtsForm;
    ftsGEditAttPtsOffsetEdgeForm* m_pEditAttPtsOffsetEdgeForm;
    ftsGEditAttLinesForm* m_pEditAttLinesForm;

    ftsGExplorerFragment* partFeaturesFragment;
    ftsGSketchExplorerFragment* featureSectionSketchFragment;
    ftsGSketchExplorerFragment* featurePathSketchFragment;
    //    gfw_ExplorerFragment      *assyFeaturesBranch;

    ftsGExplorerFragment* assyInstancesFragment;
    ftsGExplorerFragment* assyConstraintsFragment;
    ftsGExplorerFragment* assyFeaturesFragment;
    ftsGSketchExplorerFragment* assyFeatureSectionSketchFragment;

    // following needed to support rename
    gtkGFeatListProxy* featProxy;
    gfwRepository* featureRepository;
    gfwRenameForm* renameForm;
};

#endif  // #ifdef ftsGFeatureToolsetGui_h