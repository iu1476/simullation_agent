/* -*- mode: c++ -*- */
#ifndef SAMQueryProxy_h
#define SAMQueryProxy_h


// Begin local includes

#include <SQTIAPI.h>
#include <QObject>

#include <qryGProxy.h>
#include <cowListString.h>


// Forward declarations

class SAMGuiCommand;


/**
 *  This class is designed for the query proxy objects for modes.  The
 *  SAMQueryProxy object populates the values of the keywords included by its
 *  associated command (which is given through the constructor) whenever it
 *  receives a query result.
 *
 *  The only reason why this class also derives from the QObject class is to
 *  allow the SAMForm class to store the associated proxy objects into an
 *  QObjectList object.
 */
class SQTIAPI SAMQueryProxy : public QObject, public qryGProxy
{
    Q_OBJECT

public:
    /// Constructor that creates a proxy with the object name of the given
    /// command.
    SAMQueryProxy(
        SAMGuiCommand* command,           ///< Command used to supply the keywords.
        bool setKeywordDefaults = false   ///< true if the proxy should set command keywords' default values as well as their current values; or false if current values only.
    );

    /// Constructor that creates a proxy with the given object name.
    SAMQueryProxy(
        SAMGuiCommand* command,           ///< Command used to supply the keywords.
        const QString& objectName,       ///< Query object name.
        bool setKeywordDefaults = true  ///< true if the proxy should set command keywords' default values as well as their current values; or false if current values only.
    );

    /// Destructor.
    ~SAMQueryProxy();

private:

    /// Undefined copy constructor (this class has no copy semantics).
    SAMQueryProxy(const SAMQueryProxy&);

    /// Undefined assignment operator (this class has no copy semantics).
    SAMQueryProxy& operator=(const SAMQueryProxy&);

public:

    /// Registers a query for the proxy's object.
    void registerQuery();

    /// Unregisters the query for the proxy's object.
    void unregisterQuery();

    /// Returns the command, which is used to supply the keywords.
    SAMGuiCommand* getCommand() const { return guiCommand; }

    /// Returns the current query object name.
    QString getObjectName() const { return queryObjectName; }

protected:

    // Data members

    SAMGuiCommand* guiCommand;          ///< 376, 47 Command used to supply the keywords.
    QString      queryObjectName;      ///< 384, 48; 392, 49 Query object name (empty if using the object name of the command).
    bool        setKwDefaults;        ///< 400 true if the proxy should set the command keywords' default values as well as their current values; or false if current values only.

private:

    /// Qurey callback that sets the keyword values based on the query results
    /// (kernel state). 
    static void queryCB(
        void* clientData,               ///< Proxy object.
        bool queryIsValid               ///< true if the query result is valid.
    );

    /// Returns a list of strings that contains the segments of the given
    /// object name.
    static cowListString parseObjectName(
        const QString& objectName      ///< Query object name.
    );

    // Data members

    bool queryObjectSet;        ///< 401, true if the query path has been set.
    bool queryRegistered;       ///< 402, true if the proxy has registered a query.
};


#endif  // #ifdef afxI_SAMQueryProxy_h