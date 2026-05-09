/* -*- mode: c++ -*- */
#ifndef gtkGPartDisplayManager_h
#define gtkGPartDisplayManager_h

// Begin Local Includes

#include <cowMap.h>
#include <gtkCDisplayEnums.h>
#include <gtkGPartDisplayState.h>
#include <omiSingleton.h>
#include <sesGCurrentViewProxy.h>


class QString;
class omuArguments;


COWMAP_ITER_DECL(int, gtkGPartDisplayState, PartDispStateMap);


class gtkGPartDisplayManager
	: public omiSingleton<gtkGPartDisplayManager>
{
	friend class omiSingleton<gtkGPartDisplayManager>;

public:

	// Destructor:

	~gtkGPartDisplayManager();

private:
	// Constructor:
	gtkGPartDisplayManager();

	// Copy constructor and operators with no definitions:
	gtkGPartDisplayManager(const gtkGPartDisplayManager&);
	gtkGPartDisplayManager& operator=(const gtkGPartDisplayManager&);

public:

	// Interface for accessing/querying/setting GUI state of a viewport:
	// int -- viewport ID

	inline const gtkGPartDisplayState& ConstGet(int) const;
	inline gtkGPartDisplayState& Get(int);

	inline bool IsMember(int) const;

	bool InsertMember(int vp);

	// Interface for sending a command (when needed) to change display of
	// assembly-related objects in the current viewport after switching the
	// module GUI:

	void AdjustDisplay(
		const QString&		 // new module name
	);

private:

	// Static method used as a query callback for the current viewport:

	static void CurrentViewportCB(void*, bool);

	// Static method called by AdjustDisplay() to fill in proper command
	// arguments based on the given state:

	static void GetAdjustDisplayCommandArg(
		omuArguments&,		 // command argument
		const QString&,		 // argument keyword name
		gtkCDisplayStateEnum, // GUI display state
		bool,				 // kernel display state
		const QString&,		 // new module name
		const QString&		 // primary module name
	);

	// Members:

	PartDispStateMap guiStateMap; // display state for all viewports

	sesGCurrentViewProxy curVpProxy; // 24 query proxy for current viewport

	int storedVpID; // 464, 116

};


//
// Inline methods
//
// viewport ID
inline const gtkGPartDisplayState& gtkGPartDisplayManager::ConstGet(int vpID) const
{
	return (guiStateMap.ConstGet(vpID));
}

// viewport ID
inline gtkGPartDisplayState& gtkGPartDisplayManager::Get(int vpID)
{
	return (guiStateMap.Get(vpID));
}

// viewport ID
inline bool gtkGPartDisplayManager::IsMember(int vpID) const
{
	return (guiStateMap.IsMember(vpID));
}

#endif // #ifdef gtkGPartDisplayManager_h