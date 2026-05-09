/* -*- mode: c++ -*- */
#ifndef gfwExtendedListWidget_h
#define gfwExtendedListWidget_h


// Begin local includes
#include <QWidget>
#include <SQTGAPI.h>

// Forward declarations
class SAMListWidget;
class QPushButton;
class QWidget;
class gfwRepository;
class qryGProxy;


/// Flags for extended reference combo box options.
enum 
{
    EXTLISTWIDGET_CHECKBUTTON      =  0x00200000, ///< Use a check button instead of a label.
    EXTLISTWIDGET_RADIOBUTTON      =  0x00400000  ///< Use a radio button instead of a label.
};


// This class supports a combo box showing the contents of a given object
// container and having an associated Create button that, when pressed, invokes
// a procedure to create a new object for the container.
class SQTGAPI gfwExtendedListWidget : public QWidget
{
    Q_OBJECT
public:

    // Constructor.
    // Note: A proxy may be given instead of a repository if the combo box is
    //       to list just a filtered subset of the objects in the container.
    gfwExtendedListWidget(
        QWidget *parent,            // Parent widget.
        int ncols,                    // Number of columns in combo box.
        int nvis,                     // Number of visible items in list.
        const QString &labelText,    // Label string.
        const QString &buttonText,   // Text string for the "Create" button.
        gfwRepository *repository,     // Object repository.
        qryGProxy *containerProxy = 0, // Object container proxy.
        uint opts = 0
    );

    // Destructor.
    ~gfwExtendedListWidget();

    // Enables the widget.
    virtual void enable();

    // Disables the widget.
    virtual void disable();

    // Sets the state of the leading check button (if existed).
    void SetToggleValue( bool checked );

    // Sets the read-only state of the widget.
    void setReadOnlyState(bool readonly = true);

    // API's to access internal widgets.
    // Note: Use those API's only when absolutely necessary.  They may not be
    //       supported in the future.
    SAMListWidget * ListWidget() { return m_listwidget; }
    QPushButton * CreateButton() { return m_createButton; }

private:

    SAMListWidget *m_listwidget; // 256, 32
    QPushButton *m_createButton; // 264, 33
    bool m_isTogglable; // 272
    gfwRepository *m_repository; // 280, 35
};


#endif
