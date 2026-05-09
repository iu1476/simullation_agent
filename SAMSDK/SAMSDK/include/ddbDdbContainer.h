#ifndef ddbDdbContainer_h
#define ddbDdbContainer_h

// Begin local includes
#include <ddrRoot.h>
#include <ddbDdb.h>
#include <cowCOW.h>

// Forward declarations
class clsClassRegistrar;

class ddbDdbContainer
{
public:
    ddbDdbContainer();

    // load either an old-style or a new style odb
    ddbDdb LoadDdb(
        const QString& file,
        const QString& alternatePersistentName = QString()
    );

    // open a new style odb - throws an exception when opening old style odbs
    ddbDdb OpenDdb(
        const QString& file,
        bool readOnly,
        const QString& alternatePersistentName = QString()
    );
    ddbDdb OpenH5(
        const QString& name, const QString& fileName, const QString& description,
        bool readOnly,
        const QString& alternatePersistentName = QString()
    );

    ddbDdb CreateDdb(const QString& fileName, const QString& desc);
    ddbDdb getByFileName(const QString& fileName);
    ddbDdb getByPersName(const QString& persName);

    void SaveDdb(const ddbDdb& ddb);
    void CloseDdb(const ddbDdb& ddb);

private:
    ddbDdb OpenDdb(
        const QString& file,
        bool readOnly,
        const bool allowOldStyleOdbs,
        const QString& alternatePersistentName = QString()
    );

    ddbDdb OpenH5(
        const QString& name,
        const QString& path,
        const QString& description,
        bool readOnly,
        const bool allowOldStyleOdbs,
        const QString& alternatePersistentName = QString()
    );
};

ddbDdb ddbOpenDdb(const QString&, bool readOnly);
ddbDdb ddbOpenH5(const QString& name,
    const QString& path,
    const QString& description, bool readOnly);

// Define class handler
COWCOW_DECL(ddbDdbContainer);

#endif