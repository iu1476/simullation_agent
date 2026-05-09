#ifndef dbcDatabase_h
#define dbcDatabase_h

// Begin local includes
#include <typTypeTag.h>
#include <qstring.h>
#include <cowList.h>
#include <cowListString.h>
#include <cowListUint.h>
#include <romTransporter.h>
#include <clsClassRegistrar.h>

class dbcDatabase
{
    //class members
protected:
    romTransporter* m_Transporter; //transporter
    clsClassRegistrar* m_ClassRegistrar; //class register
    QString m_DatabaseName; //database name
    QString m_DatabaseComment; //database comment
    cowListString m_TableNames;
    cowListUint m_TableIDs;
public:
    //class methods
    dbcDatabase(const QString& databaseName, const QString& magic, const QString& databaseComment);
    virtual ~dbcDatabase();
    int ReadCatalogInfo(void);
    inline cowListString& GetDatabaseTableNames() { return m_TableNames; }
    inline cowListUint& GetDatabaseTableIDs() { return m_TableIDs; }
    inline romTransporter* Transporter() const { return m_Transporter; };
    inline clsClassRegistrar* Registry() const { return m_ClassRegistrar; };
    inline const QString& GetDatabaseName() const { return m_DatabaseName; }
private:
    //These methods are being disabled
    dbcDatabase(const dbcDatabase&);
    const dbcDatabase& operator=(const dbcDatabase&);
};


#endif //dbcDatabase_h