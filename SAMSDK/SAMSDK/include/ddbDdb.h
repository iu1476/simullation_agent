#ifndef ddbDdb_h
#define ddbDdb_h

// Begin local includes
#include <QString>
#include <ddrDdbShortcut.h>
#include <ddrProductAddOn.h>
#include <ddrProductAddOnList.h>

// Forward declarations
class ddbResult;
class ddbUserData;
class ddbCustomData;
class ddbModel;
class odiKModel;

class ddbDdb
{
public:
    ddbDdb(ddrDdbShortcut shortcut);
    ddbDdb() : shortcut() {};

    ~ddbDdb();

    const QString& FileName() const;

    ddbResult Result();

    ddbResult result() const;

    ddbUserData UserData();
    ddbUserData userData() const;
    bool hasUserData() const;

    ddbCustomData CustomData();
    ddbCustomData customData() const;
    bool hasCustomData() const;

    ddbModel Model(const QString& modelName = "Default Model");
    ddbModel model(const QString& modelName = "Default Model") const;
    void releaseModel() const;

    QString modificationTime() const;
    QString creationTime() const;
    QString analysisVersion() const;
    int databaseVersion() const;
    ddrProductAddOnList productAddOns() const;
    void setAnalysisVersion(const QString& analVer);
    void setProductAddOns(const ddrProductAddOnList& addOns);
    QString sequenceData();
    void setSequenceData();
    bool onlyHasUserDefinedData() const;
    void setOnlyHasUserDefinedData(bool);
    QString description() const;
    void setDescription(const QString& desc);
    void Save();
    void SaveWithoutTimeUpdate();
    void FlushDatabase();
    void FlushDatabaseOnly();
    QString CheckNODBCache();
    ddrDdbShortcut Shortcut() const { return shortcut; }

    bool hasModel(const QString& modelName) const;

private:
    ddrDdbShortcut shortcut; // 0
};

// Define class handler
COWCOW_DECL(ddbDdb);

#endif