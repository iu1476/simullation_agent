/* -*- mode: c++ -*- */
#ifndef gfwRepository_h
#define gfwRepository_h

// Includes


// Begin Local Includes
#include <SQTGAPI.h>
#include <gfwManagementFunctions.h>
#include <SAMItemProvider.h>
#include <cow2DArrayString.h>
#include <cowListString.h>
#include <SAMSequenceString.h>

// Forward declarations
class qryGDictProxy;

/**
   This class is a GUI-side interface to some object repository.
 */
class SQTGAPI gfwRepository : public gfwManagementFunctions
{
    Q_OBJECT

public:

public slots:

    void onCmdGetStringValue(QString&);
    void onCmdGetVersion(int&);

    virtual int onCmdHandleDelete(QObject*, uint, void*);
    int onCmdDeleteWarning(QObject*, uint, void*);

    int onCmdHandleSuppress(QObject*, uint, void*);
    int onCmdHandleResume(QObject*, uint, void*);

public:

    /// Constructor.
    gfwRepository(qryGDictProxy* dictProxy);

    /// Destructor.
    virtual ~gfwRepository();

    /// Returns the path to the container, eg. mdb.models['Model-1']
    virtual QString getContainerPath() const;

    /// Returns the name of the container, eg. parts
    virtual QString getContainerName() const;

    /// Returns the copy constructor name.
    virtual QString getCopyConstructor() const;

    /// Returns the prefix for new items ex. 'Part', 'XYData', 'BC', 'Material'
    virtual QString getNewItemPrefix() const;

    /// Returns the default name for a new item, ex. 'Part-1', 'XYData-3'.
    /// The number is increased starting from 1.
    virtual QString getDefaultNewItemName() const;
    virtual QString getDefaultNewItemName(const QString baseName) const;

    /// Throws an exception if the name for the new item is incorrect.
    virtual void verifyNewItemName(
        const QString& name,                   ///< New item name.
        const QString& sourceName = QString() ///< Renamed item (only for renaming)
    );

    /// Checks whether this repository contains an item with the
    /// given name, and if so returns it. If no item is found,
    /// an empty string is returned.
    virtual QString findItem(const QString& name) const;

    /// Registers the repository proxy. The proxy will be registered only
    /// the first time this function is called. Subsequent invocations
    /// will only increase the registration count.
    void registerProxy();

    /// Unregisters the repository proxy. There should be exactly one
    /// call to unregisterProxy() that matches previous registerProxy()
    /// invocations.
    void unregisterProxy();


    /// Returns true if the proxy is currently registered.
    bool isProxyRegistered() const;

    /// Sets the repository proxy.
    void setProxy(qryGDictProxy* proxy);

    /// Fetch the summary from the repository
    cow2DArrayString summary() const { return m_summary; }

    /// Fetch the names from the repository
    cowListString itemNames() const { return m_itemNames; }

    /// Fetch the proxy from the repository
    qryGDictProxy* ContainerProxy() { return containerProxy; }


    /// Unpack the item name from that returned from ID_GETSTRINGVALUE
    /// This is useful to ver-ride when the explorer fragment defines cmdString
    virtual QString UnpackNameFromIDString(const SAMSequenceString& seq) const
    {
        return seq.getStringValue(0);
    }

    virtual QString UnpackNameFromIDString(const QString& sourceNames) const;


protected:
    // Content operations

    /// Function called when the repository contents have
    /// changed. This implementation updates the summary
    /// 2D array string and increases the content version.
    virtual void onContentsChanged();

    /// Sends commands deleting the items from this repository.
    virtual void deleteItems(
        const SAMSequenceString& seq    ///< Names of items to delete.
    );

    virtual void suppressItems(
        const SAMSequenceString& seq    ///< Names of items to suppress.
    );
    virtual void resumeItems(
        const SAMSequenceString& seq    ///< Names of items to resume.
    );

    virtual QString suppressCmd(const QString&);
    virtual QString resumeCmd(const QString&);

    /// Returns the message that will be presented to the user
    /// before deleting items.
    virtual QString getDeleteConfirmMsg(
        const QString& items           ///< Formatted string with item list.
    ) const;


    // Searches for an item in the given container.
    static QString findItem(qryGDictProxy* proxy, const QString& name);

    static void proxyCB(void* self, bool ok);

    // Members accessible to derived classes

    qryGDictProxy* containerProxy;     ///< 16, 2 Proxy for the repository container.
    int registrationCnt;              ///< 24, 6 Number of times the proxy was registered.

    SAMItemProvider contents;           ///< 32, Repository contents
    cowListString m_itemNames;         ///< 64, Names of objects in the repository container.
    cow2DArrayString m_summary;        ///< 96, Summary information for objects in the repository container.
};


#endif  // #ifdef gfwRepository_h