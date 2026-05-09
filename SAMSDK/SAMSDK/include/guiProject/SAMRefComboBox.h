/* -*- mode: c++ -*- */
#ifndef SAMRefComboBox_h
#define SAMRefComboBox_h


// Begin local includes 

#include <SQTIAPI.h>
#include <SAMComboBox.h>
#include <QString>


// Forward declarations

class qryGProxy;
class QString;


/**
 * This class implements a combo box whose contents show the names of all
 * objects in a given repository.  The contents will automatically update upon
 * changes of the repository.
 */
class SQTIAPI SAMRefComboBox : public SAMComboBox
{
    Q_OBJECT

public:

    /// Constructor.
    SAMRefComboBox(
        QWidget* p,          ///< Parent widget.
        int ncols,             ///< Number of columns in the combo box.
        int nvis              ///< Number of visible items in the combo box.
    );

    /// Destructor.
    ~SAMRefComboBox();

    /// Sets the query proxy of a repository for the combo box.  Once the combo
    /// box registers with the proxy, the contents of the combo box will show
    /// the names of all objects in the repository and will automatically
    /// update upon changes of the repository.
    void setProxy(
        qryGProxy* repositoryProxy,    ///< Repository proxy.
        bool doRegister = true        ///< true to register with the proxy.
    );

    /// Registers with the repository query proxy.
    void registerProxy();

    /// Un-registers with the repository query proxy.
    void unregisterProxy();

    /// Disregards the repository query proxy. This method should only be called
    /// if this widget is deleted during GUI finalization when unregistering
    /// is not appropriate anymore.
    /// Please consult somebody from IP Architecture before using this function.
    void dropProxy();

    /// Returns true if the SEL_COMMAND/SEL_CHANGED message handler currently
    /// being processed is triggered by a notification from the repository
    /// query proxy about repository changes.
    bool isProxyNotification() const;

private:

    // Proxy registration callback.
    static void proxyCB(void*, bool);

    qryGProxy* m_repositoryProxy;      // Repository query proxy.
    bool m_proxyRegistered;             // true if the combo box has registered
                                        // with the proxy.
    int  m_proxyNotification;           // >0 if message handler is called by
                                        // proxyCB().
    QString m_selectionByProxy;        // Text of the selected item after the
                                        // combo box is updated upon proxy
                                        // notification.
};

#endif  // SAMRefComboBox_h