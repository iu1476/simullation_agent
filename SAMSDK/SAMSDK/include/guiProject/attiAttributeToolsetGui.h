/* -*- mode: c++ -*- */
#ifndef attiAttributeToolsetGui_h
#define attiAttributeToolsetGui_h

//
// Includes
//

// Begin Local Includes


#include <SAMToolsetGui.h>
#include <omiSingleton.h>
#include <omuPrimType.h>

//
// Forward Declarations
//

class SAMMenuCommand;
class SAMMenuPane;
class SAMToolButton;
class sesGAssemblyDisplayProxy;
class sesGPartDisplayProxy;

class attiAttributeToolsetGui :
	public SAMToolsetGui,
	public omiSingleton<attiAttributeToolsetGui>
{
	Q_OBJECT


public slots:
	void onCmdShowBeam(bool);
	void onCmdHidePointMass(bool);
	void onCmdShowBeamOrientation(bool);
	void onCmdShowLoadBC(bool);

public:
	static attiAttributeToolsetGui* getattiAttributeToolsetGui();
	// Class Interface:
	attiAttributeToolsetGui();
	~attiAttributeToolsetGui();

	/// Creates the toolset's menu items.
	void createMenuItems(
		QWidget* parent	 ///< Parent Widget.
	);

	/// Creates the toolsets's toolbar items.
	void createToolbarItems();

	/// Activates the toolset. If no mode factory, then this can be empty.
	virtual void activate();

	void setLoadBCActionVisible(bool visible);
	void setLoadBCActionChecked(bool Checked);
	void setMassActionVisible(bool visible);

private:

	// Copy constructor and operators with no definitions:

	attiAttributeToolsetGui(const attiAttributeToolsetGui&);
	attiAttributeToolsetGui& operator=(const attiAttributeToolsetGui&);

	static void contextCB(void* clientPtr, bool dataIsValid);

	QAction* BeamAction;
	QAction* MassAction;
	QAction* BeamOrientationAction;
	QAction* LoadBCAction;
};
#endif // #ifdef attiAttributeToolsetGui_h