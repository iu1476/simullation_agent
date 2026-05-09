/* -*- mode: c++ -*- */
#ifndef ViewToolsetGui_h
#define ViewToolsetGui_h

//
// Includes
//

// Begin Local Includes

#include <SQTGAPI.h>
#include <SAMToolsetGui.h>
#include <omiSingleton.h>
#include <omuPrimType.h>
#include <mmgGRemoteModeInstaller.h>

//
// Forward Declarations
//

class SAMMenuCommand;
class SAMMenuPane;
class SAMToolButton;
class sesGAssemblyDisplayProxy;
class sesGPartDisplayProxy;

class SQTGAPI ViewToolsetGui :
	public SAMToolsetGui,
	public omiSingleton<ViewToolsetGui>
{
	Q_OBJECT


public slots:


public:

	// Class Interface:
	ViewToolsetGui();
	~ViewToolsetGui();

	/// Returns a instance.
	static ViewToolsetGui* getViewToolsetGui();

	/// Creates the toolset's menu items.
	void createMenuItems(
		QWidget* parent	 ///< Parent Widget.
	);

	void createToolbarItems();

private:

	ViewToolsetGui(const ViewToolsetGui&);
	ViewToolsetGui& operator=(const ViewToolsetGui&);

	static void contextCB(void* clientPtr, bool dataIsValid);

	mmgGRemoteModeInstaller  miPan; // 280
	mmgGRemoteModeInstaller  miRotate; // 488
	mmgGRemoteModeInstaller  miMagnifyZoom; // 696
	mmgGRemoteModeInstaller  miTwoPtZoom; // 904
	mmgGRemoteModeInstaller  miAutoFit; // 1320

	mmgGRemoteModeInstaller  miCannedFront; // 1528
	mmgGRemoteModeInstaller  miCannedBack; // 1736
	mmgGRemoteModeInstaller  miCannedTop; // 1944
	mmgGRemoteModeInstaller  miCannedBottom; // 2152
	mmgGRemoteModeInstaller  miCannedLeft; // 2360
	mmgGRemoteModeInstaller  miCannedRight; // 2568
	mmgGRemoteModeInstaller  miCannedLeft2;
	mmgGRemoteModeInstaller  miCannedRight2;
	mmgGRemoteModeInstaller  miCannedTop2;
	mmgGRemoteModeInstaller  miCannedIso; // 2776
	mmgGRemoteModeInstaller  miCannedIso2; // 
};
#endif 