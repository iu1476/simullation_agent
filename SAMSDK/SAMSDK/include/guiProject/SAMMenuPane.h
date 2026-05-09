/* -*- mode: c++ -*- */
#ifndef SAMMenu_h
#define SAMMenu_h

// Includes

// Begin local includes
#include <SQTIAPI.h>
#include <QMenu>

// Forward declarations
class SAMGuiObjectManager;

/**
 *  This class provides the interface for creating an FXMenuPane
 *  and performing various management activities on it.
 */
class SQTIAPI SAMMenu : public QMenu
{
	Q_OBJECT
public:

	/// Constructor.
	///< Manager of the pane.
	SAMMenu(SAMGuiObjectManager* owner, const QString& title, SAMMenu* parent = nullptr);

	/// Destructor.
	~SAMMenu();

private:

	/// Undefined copy constructor (this class does not have copy semantics).
	///< Object to be copied.
	SAMMenu(const SAMMenu& source);
	
	/// Undefined assignment operator (this class does not have copy semantics).
	///< Source object for assignment values.
	SAMMenu& operator=(const SAMMenu& source);

	// menu caption holder of this pane
	SAMGuiObjectManager* owner; // 248, 31
	bool removePane; // 256
};
#endif  // #ifdef SAMMenuPane_h