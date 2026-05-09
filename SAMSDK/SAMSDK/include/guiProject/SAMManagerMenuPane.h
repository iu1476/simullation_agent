/* -*- mode: c++ -*- */
#ifndef SAMManagerMenuPane_h
#define SAMManagerMenuPane_h

// Begin local includes

#include <SQTIAPI.h>
#include <SAMMenuPane.h>

#include <QString>

class SAMGuiObjectManager;

// Class definition

/**
 * This class is a menu pane that is capable of automatically updating
 * its items.
 *
 * It is possible to set up the SAMManagerMenuPane object to have its
 * items automatically synchronized with some item
 * provider. The item provider can be any QObject that returns
 * a 2D array string from the ID_GETSTRINGVALUE command (see
 * SAM2DArrayString for the string syntax). The first column of the
 * returned array will be used for the menu item labels. The menu
 * pane will query the item provider for the item labels during
 * the GUI update.
 *
 * Additionally if the item provider handles CAE_GET_VERSION,
 * the SAMManagerMenuPane will use the version information to avoid
 * unnecessary updating.
 *
 * In the automatically updated menu panes, SEL_COMMAND messages
 * from the items are sent to the target of the menu pane.
 *
 * If the item provider is NULL, then SAMManagerMenuPane behaves like
 * an ordinary menu pane.
 */
class SQTIAPI SAMManagerMenuPane : public SAMMenu
{
    Q_OBJECT

public:
    void onCmdGetStringValue(QString&);

public:

    /// Constructor
    SAMManagerMenuPane(
        SAMGuiObjectManager* owner,     ///< Manager of the pane.
        const QString& title,      ///< Label for the pane's dialog.
        QObject* provider = NULL,      ///< Provider for the widget items.
        QObject* tgt = NULL,           ///< Message target.
        uint sel = 0,             ///< Message ID.
        bool fwdUpd = false,           ///< Forward updates from items.
        int colOffset = 0               ///< Display column offset
    );

    /// Creates this object and only visible children.
    void create();

    /// Sets the provider of this object items.
    void setItemProvider(QObject* cp);

    /// Returns the provider of this object items.
    QObject* getItemProvider() const;

    /// Sets the dialog title.
    void setDialogTitle(const QString& title);

    /// Returns the dialog title.
    QString getDialogTitle() const;

    /// Sets item update forwarding.
    void setForwardUpdates(bool val);

protected:

    /// Fills the pane with items from the first column of the array string.
    void setItemsFromArrayString(const QString& arrstr);

    /// Version of this widget items.
    uint itemVersion;

    /// Object providing items for this list.
    QObject* itemProvider;

    /// Latest item that was contacting this menu.
    QObject* lastItem;

    /// Title for the dialog shown for more items.
    QString dialogTitle;

    /// Flag specifying if SEL_UPDATE messages from items should be forwarded to the target.
    bool forwardUpdates;

    /// Pipulating column offset
    int columnOffset;
};


#endif  // SAMManagerMenuPane_h