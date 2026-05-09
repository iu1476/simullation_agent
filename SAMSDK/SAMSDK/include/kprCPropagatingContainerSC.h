/*   -*- mode: c++ -*-   */
#ifndef kprCPropagatingContainerSC_h
#define kprCPropagatingContainerSC_h


// Begin local includes
#include <dbcOldClassVersion.h>


// Forward declarations
class dbcRow;


template <class PropagatingEO>
class kprCPropagatingContainer_203 : public dbcOldClassVersion
{
public:
    void InitializeMetadata( clsClassRegistrar & );
    void SchemaChanges(dbcDatabaseConverter&);

private:
    static void *Upgrade_203_510(const dbcRow& oldRow, dbcRow& newRow, int versionNumber);
};


#endif
