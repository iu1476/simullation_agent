/* -*- mode: c++ -*- */
#ifndef rgnGRegionToolsetGui_h
#define rgnGRegionToolsetGui_h

//
// Begin Local Includes
//
#include <rgnRGNAPI.h>
#include <mmgGModeInstaller.h>
#include <mmgGRemoteModeInstaller.h>
#include <rgnGSetProxy.h>
#include <rgnGSurfaceProxy.h>

#include <SAMToolsetGui.h>
#include <omiSingleton.h>
#include <rgnGSurfaceRepository.h>
#include <rgnGSetRepository.h>
#include <omuPrimType.h>


//
// Forward declarations
//

class gfwExplorerFragment;
class rgnGRegionManagerDB;

class mmgGModeInstaller;
class modGManagedForm;
class mmgGFormInstaller;

class rgnGErrorCreateSetForm;
class rgnGSetRenameManagementFunc;
class rgnGSurfaceCreateManagementFunc;
class rgnGSurfaceEditManagementFunc;

class rgnGRegionListForm;
class rgnGRegionViewForm;
class rgnGObjectListForm;
class rgnGRegionInputForm;
class rgnGRegionImportFromSessionForm;
class rgnGSelectSetForm;

class SAMMenu;

//
// Class definition
//

class RGNAPI rgnGRegionToolsetGui : public SAMToolsetGui, public omiSingleton<rgnGRegionToolsetGui>
{
	Q_OBJECT
    // Friend class:
    friend class omiSingleton<rgnGRegionToolsetGui>;

public:
    // Destructor
    ~rgnGRegionToolsetGui();


    /// Activates the toolset.
    virtual void activate();

    /// Deactivates the toolset.
    virtual void deactivate();

    /// Creates the toolset's menu items.
    void createMenuItems(
        SAMMenu* parent	    ///< Parent Widget.
    );


    void hideSurfaceTool();

    rgnGSetRepository* SetRepository() const
    {
        return setsRepository;
    }

    rgnGSurfaceRepository* SurfaceRepository() const
    {
        return surfaceRepository;
    }

    rgnGSetProxy* SetProxy() const { return setProxy; }
    rgnGSetProxy* ExtendedSetProxy() const { return extendedSetProxy; }
	rgnGSetProxy* InternalSetProxy() const { return internalSetProxy; }
    rgnGSurfaceProxy* SurfaceProxy() const { return surfaceProxy; }
	rgnGSurfaceProxy*ExtendedSurfaceProxy() const { return extendedSurfaceProxy; }
	rgnGSurfaceProxy*InternalSurfaceProxy() const { return internalSurfaceProxy; }
    // proxy accessors
    cowListString SetKeys() { return setProxy->Keys(); }
    cow2DArrayString SetSummary() { return setProxy->Summary(); }

    // some Step guiLog scripts do not set their viewport context correctly
    // and the current context is set to omu_PART. So the following
   // set/surface path builder takes omu_ASSEMBLY as the default.
    QString BuildSetsCmd(const QString& set_string, omuObjectToDisplayTypeEnm displayType = omu_ASSEMBLY) const;
    QString BuildSkinsCmd(const QString& set_string, omuObjectToDisplayTypeEnm displayType = omu_ASSEMBLY) const;
    QString BuildStringersCmd(const QString& set_string, omuObjectToDisplayTypeEnm displayType = omu_ASSEMBLY) const;
    QString BuildSurfacesCmd(const QString& surf_string, omuObjectToDisplayTypeEnm displayType = omu_ASSEMBLY) const;

    cowListString RegionSurfaceKeys() { return surfaceProxy->Keys(); }
    cow2DArrayString RegionSurfaceSummary() { return surfaceProxy->Summary(); }

    /// Creates model tree branches under the part/ assembly branch. Adds the
    /// current module as capable of editing sets, optionally
    /// sets the current module as the primary module for editing
    /// sets. This function may be called many times.
    void createSetFragment(
        const QString& moduleName,
        bool for_part, // true for part sets, false for assy sets
        bool primary = false);

    void createSurfaceFragment(
        const QString& moduleName,
        bool for_part, // true for part sets, false for assy sets
        bool primary = false);

    void HideSurfaceCreate();

protected:

    rgnGRegionToolsetGui();              // Constructor

private:

    QString BuildRegionsCmd(const QString& string, omuObjectToDisplayTypeEnm displayType, const QString& repos) const;

    void SplitStringIntoInstanceAndRegion(  // utility
        const QString& string,
        QString& instName,
        QString& regionName) const;

    SAMMenu* surfPane; // 280, 35
    SAMMenu* setsPane; // 288, 36
    // todo, SAMMenuCascade* surfCascade; // 296, 37
    SAMMenuCommand* specialSurfaceCreateCmd; // 304, 38

    // Forms
    rgnGErrorCreateSetForm* errorCreateSetForm; // 312, 39
    rgnGRegionListForm* rgnListForm; // 320, 40
    rgnGRegionViewForm* rgnViewForm; // 320, 40
	rgnGRegionInputForm *rgnInputForm;
	rgnGSelectSetForm* rgnSelectSetForm;

    rgnGObjectListForm* rgnObjectListForm; // 328, 41
	rgnGRegionImportFromSessionForm* importFromSessionForm;


    //////////////////////////////////////////////////////////
    // Sets and Surfaces Management.
    rgnGSurfaceProxy* surfaceProxy; // 336, 42
	rgnGSurfaceProxy* extendedSurfaceProxy; 
	rgnGSurfaceProxy* internalSurfaceProxy; 
    rgnGSetProxy* setProxy; // 344, 43
    rgnGSetProxy* extendedSetProxy; // 352, 44
	rgnGSetProxy* internalSetProxy; // 352, 44


    rgnGSurfaceRepository* surfaceRepository; // 360, 45
    rgnGSetRepository* setsRepository; // 368, 46

    gfwExplorerFragment* partSetsFragment; // 376, 47
    gfwExplorerFragment* assySetsFragment; // 384, 48

    gfwExplorerFragment* partSurfacesFragment; // 392, 49
    gfwExplorerFragment* assySurfacesFragment; // 400, 50

private slots:
	void ImportFromSessionUi();
};

#endif  // #ifdef rgnGRegionToolsetGui_h