#ifndef dbcOldClassVersion_h
#define dbcOldClassVersion_h
// Begin local includes
//#include <mem_AllocationOperators.h>
#include <cowCountedHld.h>
#include <cowList.h>
// End local includes

// Forward declarations
class dbcOldClassVersion;
class dbcDatabaseConverter;
class clsClassRegistrar;

COWCOUNTEDHLD_DECL(dbcOldClassVersion, dbcOldClassVersionHld);
typedef dbcOldClassVersionHld* dbcOldClassVersionHldPtr;
COWLIST_ITER_DECL(dbcOldClassVersionHld, dbcListOldClassVersionHld);
COWLIST_ITER_DECL(dbcOldClassVersionHldPtr, dbcListOldClassVersionHldPtr);


// This is an interface for the upgrade of persistent classes.
// Old versions of those classes must be derived from this class and must
// appropriately implement InitializeMetadata() with old schema.

// For classes that are to be upgraded, derive the fac_Class_VER old versions
// of classes from this one and register them with DBC_INIT_CLASS_METADATA_OLD in
// the fac_initialize.txt file. Then, override the virtual methods and 
// implement conversion in those methods.

//class dbcOldClassVersion
class dbcOldClassVersion 
{
public:
    virtual ~dbcOldClassVersion();

    virtual void InitializeMetadata( clsClassRegistrar &reg ) = 0;

    virtual void SchemaChanges( dbcDatabaseConverter &dbc );
    virtual void ClassesToDelete( dbcDatabaseConverter &dbc );
    virtual void ClassesToRename( dbcDatabaseConverter &dbc );
    virtual void TablesToRename( dbcDatabaseConverter &dbc );
};


#endif
