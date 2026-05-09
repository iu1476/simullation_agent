/* -*- mode: c++ -*- */
#ifndef SAMManagerButton_h
#define SAMManagerButton_h

// Begin local includes

#include <SQTIAPI.h>

#include <QPushButton>


class SAMGuiObjectManager;
class QString;

class SQTIAPI SAMManagerButton : public QPushButton
{
    Q_OBJECT

public:

    /// Constructor
    SAMManagerButton(
        QWidget* p,                 ///< Parent widget.
        QObject* items,                ///< Object to inquire about selected items.
        const QString& label,      ///< Label for the menu button. 
        const QIcon& icon              ///< Menu button icon.
    );

    SAMManagerButton(
        QWidget* p,                 ///< Parent widget.
        QObject* items,                ///< Object to inquire about selected items.
        const QString& label      ///< Label for the menu button. 
    );

public slots:
    void onCmdGetStringValue(QString&);

protected:
    QObject* itemList;
};


#endif  // afxI_AFXManagerButton_h