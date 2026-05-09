/*   -*- mode: c++ -*-   */
#ifndef kpfCFieldSC_h
#define kpfCFieldSC_h

// Includes
// Begin local includes
#include <dbcOldClassVersion.h>

// Class definition
class kpfCField_302: public dbcOldClassVersion
{
public: // Database interface
    void InitializeMetadata(clsClassRegistrar& reg);
    void SchemaChanges(dbcDatabaseConverter&);
};
class kpfCField_863: public dbcOldClassVersion
{
public: // Database interface
    void InitializeMetadata(clsClassRegistrar& reg);
    void SchemaChanges(dbcDatabaseConverter&);
};

#endif /* kpfCFieldSC_h */
