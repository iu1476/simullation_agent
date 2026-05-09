/* -*- mode: c++ -*- */
#ifndef kfdGDiscreteFieldToolsetGui_h
#define kfdGDiscreteFieldToolsetGui_h

//
// Begin Local Includes
//
#include <mmgGModeInstaller.h>
/*todo
#include <mmgGRemoteModeInstaller.h>
*/
#include <kfdGDiscreteFieldContProxy.h>

#include <SAMToolsetGui.h>
#include <omiSingleton.h>
#include <kfdGDiscreteFieldRepository.h>
#include <omuPrimType.h>

//
// Forward declarations
//

class gfwExplorerFragment;
class mmgGModeInstaller;
class modGManagedForm;
class mmgGFormInstaller;
class kfdGObjectListForm;

class SAMMenu;

//
// Class definition
//

class kfdGDiscreteFieldToolsetGui : public SAMToolsetGui, public omiSingleton<kfdGDiscreteFieldToolsetGui>
{

	// Friend class:
	friend class omiSingleton<kfdGDiscreteFieldToolsetGui>;

public:
	// Destructor
	~kfdGDiscreteFieldToolsetGui();

	/// Activates the toolset.
	virtual void activate();

	/// Deactivates the toolset.
	virtual void deactivate();

	/// Creates the toolset's menu items.
	void createMenuItems(
		SAMMenu* parent	    ///< Parent Widget.
	);

	KfdGDiscreteFieldRepository* DiscreteFieldRepository() const
	{
		return discreteFieldRepository;
	}

	kfdGDiscreteFieldContProxy* DiscreteFieldProxy() const { return discreteFieldProxy; }

	// proxy accessors
	cowListString DiscreteFieldKeys() { return discreteFieldProxy->Keys(); }
	cow2DArrayString DiscreteFieldSummary() { return discreteFieldProxy->Summary(); }

	void createDiscreteFieldFragment(
		const QString& moduleName,
		bool primary = false);

protected:

	kfdGDiscreteFieldToolsetGui();              // Constructor

private:
	QString BuildDiscreteFieldsCmd(const QString& string, omuObjectToDisplayTypeEnm displayType) const;
	static void contextCB(void* clientPtr, bool dataIsValid);
	void UpdateGuiOnModelChange(const QString newModelName);
	QString currentModelName;

	SAMMenu* discreteFieldPane; // 280, 35

							// Forms
	kfdGObjectListForm* kfdObjectListForm; // 328, 41

	kfdGDiscreteFieldContProxy* discreteFieldProxy; // 344, 43

	KfdGDiscreteFieldRepository* discreteFieldRepository; // 368, 46

	gfwExplorerFragment* amplitudesFragment; // 376, 47
};

#endif  // #ifdef kfdGDiscreteFieldToolsetGui_h