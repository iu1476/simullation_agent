/* -*- mode: c++ -*- */
#ifndef SAMToolBar_h
#define SAMToolBar_h

// Includes

// Begin local includes
#include <SQTIAPI.h>
#include <QToolBar>

// Forward declarations
class SAMGuiObjectManager;

/**
 *  This class provides the interface for creating an FXToolBarPane
 *  and performing various management activities on it.
 */
class SQTIAPI SAMToolBar : public QToolBar
{
	Q_OBJECT
public:

	/// Constructor.
	///< Manager of the pane.
	SAMToolBar(SAMGuiObjectManager* owner, const QString& title, bool _isModule = false);

	/// Destructor.
	~SAMToolBar();

private:

	/// Undefined copy constructor (this class does not have copy semantics).
	///< Object to be copied.
	SAMToolBar(const SAMToolBar& source);
	
	/// Undefined assignment operator (this class does not have copy semantics).
	///< Source object for assignment values.
	SAMToolBar& operator=(const SAMToolBar& source);

	// toolbar caption holder of this pane
	SAMGuiObjectManager* owner; // 248, 31
	bool removeToolbar; // 256
	bool isModule; // 264
};
#endif  // #ifdef SAMToolBarPane_h