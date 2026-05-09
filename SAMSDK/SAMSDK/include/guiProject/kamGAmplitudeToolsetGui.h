/* -*- mode: c++ -*- */
#ifndef kamGAmplitudeToolsetGui_h
#define kamGAmplitudeToolsetGui_h

//
// Begin Local Includes
//
#include <mmgGModeInstaller.h>
/*todo
#include <mmgGRemoteModeInstaller.h>
*/
#include <kamGAmplitudeContainerProxy.h>

#include <SAMToolsetGui.h>
#include <omiSingleton.h>
#include <kamGAmplitudeRepository.h>
#include <omuPrimType.h>

//
// Forward declarations
//

class gfwExplorerFragment;
class kamGAmplitudeManagerDB;

class mmgGModeInstaller;
class modGManagedForm;
class mmgGFormInstaller;

class kamGAmplitudeListForm;
class kfdGObjectListForm;

class SAMMenu;

//
// Class definition
//

class kamGAmplitudeToolsetGui : public SAMToolsetGui, public omiSingleton<kamGAmplitudeToolsetGui>
{

    // Friend class:
    friend class omiSingleton<kamGAmplitudeToolsetGui>;

public:
    // Destructor
    ~kamGAmplitudeToolsetGui();
	
    /// Activates the toolset.
    virtual void activate();

    /// Deactivates the toolset.
    virtual void deactivate();

    /// Creates the toolset's menu items.
    void createMenuItems(
        SAMMenu* parent	    ///< Parent Widget.
    );

    kamGAmplitudeRepository* AmplitudeRepository() const
    {
        return amplitudeRepository;
    }

    kamGAmplitudeContainerProxy* AmplitudeProxy() const { return amplitudeProxy; }

    // proxy accessors
    cowListString AmplitudeKeys() { return amplitudeProxy->Keys(); }
    cow2DArrayString AmplitudeSummary() { return amplitudeProxy->Summary(); }

    void createAmplitudeFragment(
        const QString& moduleName,
        bool primary = false);

protected:

    kamGAmplitudeToolsetGui();              // Constructor

private:

    QString BuildAmplitudesCmd(const QString& string, omuObjectToDisplayTypeEnm displayType) const;
	static void contextCB(void* clientPtr, bool dataIsValid);
	void UpdateGuiOnModelChange(const QString newModelName);
	QString currentModelName;

    SAMMenu* amplitudePane; // 280, 35

    // Forms
    kamGAmplitudeListForm* kfdListForm; // 320, 40
    kfdGObjectListForm* kfdObjectListForm; // 328, 41

    //////////////////////////////////////////////////////////
    // Analytical Fields Management.
    kamGAmplitudeContainerProxy* amplitudeProxy; // 344, 43

    kamGAmplitudeRepository* amplitudeRepository; // 368, 46

    gfwExplorerFragment* amplitudesFragment; // 376, 47
};

#endif  // #ifdef kamGAmplitudeToolsetGui_h