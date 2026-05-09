/* -*- mode: c++ -*- */
#ifndef SAMMenuCommand_h
#define SAMMenuCommand_h

// Includes

// Begin local includes
#include <SQTIAPI.h>
#include <QAction>

// Forward declarations
class QIcon;
class QString;
class SAMGuiObjectManager;


/**
 *  This class provides the interface for creating an FXMenuCommand
 *  and performing various management activities on it.
 *  It will use utility methods so the menu command is correctly managed for
 *  modules and toolsets.
 */
class SQTIAPI SAMMenuCommand : public QAction
{
	Q_OBJECT
public:

	/// Constructor.
	SAMMenuCommand(
		SAMGuiObjectManager* owner,	///< Creator of the menu command.
		QWidget* p,					///< Parent widget.
		const QString& label,		///< Label for the menu button.
		const QIcon& icon			///< Menu button icon.
	);

	SAMMenuCommand(
		SAMGuiObjectManager* owner,	///< Creator of the menu command.
		QWidget* p,					///< Parent widget.
		const QString& label		///< Label for the menu button.
	);

	/// Destructor.
	~SAMMenuCommand();

	// extracts and sets the accelerator from the given text
	// the text contains the accelerator after \t 
	void i_setAccelerator(const QString& text);

public slots:
	void onCmdGetStringValue(QString&);

private:

	/// Undefined copy constructor (this class does not have copy semantics).
	///< Object to be copied.
	SAMMenuCommand(const SAMMenuCommand& source);

	/// Undefined assignment operator (this class does not have copy semantics).
	///< Source object for assignment values.
	SAMMenuCommand& operator=(const SAMMenuCommand& source);

	SAMGuiObjectManager* owner;     ///< 320, 40 Owner that constructs the menu command.

};
#endif  // #ifdef SAMMenuCommand_h
