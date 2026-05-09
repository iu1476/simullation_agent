/* -*- mode: c++ -*- */
#ifndef odbOdbRepository_h
#define odbOdbRepository_h

// Begin local includes

#include <odbOdb.h>
#include <thrGlobalSingleton.h>
#include <cowBtree.h>
#include <omuPrimTuple.h>
// End local includes

COWBTREE_DECL(QString, odbOdb, odbOdbMap);

// Forward declarations
class ddbDdbContainer;
COWCOW_DECL(ddbDdbContainer);

class odbOdbRepositoryIT;
class rfmFile;

class odbOdbRepository : public thrGlobalSingleton<odbOdbRepository>
{
    friend class thrGlobalSingleton<odbOdbRepository>;
    friend class odbOdbRepositoryIT;

public:
    ~odbOdbRepository( );

    void insert(const QString& name, const odbOdb& odb);
    odbOdb& get(const QString& name);
    const odbOdb& constGet(const QString& name);
    odbOdb& operator[](const QString& name){return get(name);};
    void remove(const QString& name);
    int size();
    bool isMember(const QString& name);

private:
    odbOdbRepository();
    ddbDdbContainerCOW DdbCon; // 0
    odbOdbMap OdbMap; // 16

public:   // undocumented and unsupported
    ddbDdbContainer& DdbContainer();
    odbOdbMap& odbMap();
    bool IsFileOpen(const QString& path);
    bool IsOdbLocked(const QString& odbPath);
    bool LockOdb(const QString& odbPath);
    bool RemoveLock(const QString& odbPath);
    QString GetLockPhase( const QString& odbPath );

    void  RespondToCloseOdb(const QString&  path);
};

class odbOdbRepositoryIT 
{
public:
    odbOdbRepositoryIT(odbOdbRepository& );

	void first() { _iter.First(); }
	void next() { _iter.Next(); }
	bool isDone() const { return _iter.IsDone(); }

	const odbOdb& currentValue() { return _iter.CurrentValue(); }
	const QString& currentKey() { return _iter.CurrentKey(); }

private:
    odbOdbMapIT _iter;
    odbOdbRepository& _odbCon;
};


/////////////////////////////////////////////////////
//
// Functions
//

odbOdb& Odb( const QString& name,
              const QString& analysisTitle="",
	      const QString& description="",
              const QString& path="" );

odbOdb& openOdb( const QString& path,
		  bool  readOnly = false,
                bool  readInternalSets = false);



odbOdb& openOdb( const QString& name,
                  const QString& path,
		  bool  readOnly = false,
		  bool  checkPhase = true,
                bool  readInternalSets = false );

odbOdb& openH5(const QString& name,
    const QString& path,
    const QString& description,
    bool  readOnly = false,
    bool  checkPhase = true,
    bool  readInternalSets = false);

odbOdb& getActiveOdb();

void saveOdb(odbOdb& o);
void closeOdb(odbOdb& o);
void upgradeOdb(const QString& fileInput, const QString& fileOutput);

bool isUpgradeRequiredForOdb(const QString& fileInput);
//Undocumented and Unsupported
void upgradeRemoteOdb(const QString& fileInput, const QString& fileOutput,const QString& remoteConnectionName);
void _procsAfterConversion(int oldDatabaseVersion, const QString& fileOutput);
// 0 - up to date, 1 - needs upgrade, 2 - needs downgrade, 3 - could not determine (invalid db)
int _getOdbUpToDateStatus(const rfmFile &fileInput, int *databaseVersion = NULL);
int _getOdbUpToDateStatus(const QString &fileName, int *databaseVersion = NULL);
//this is just for internal use for testing purposes of odb upgrade
omuPrimTuple* _getOdbSchema(bool includeOldVersions);

///////////////////////////////////////////////////////
#endif // odbOdbRepository_h