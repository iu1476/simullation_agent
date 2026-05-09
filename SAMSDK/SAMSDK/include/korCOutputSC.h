/*   -*- mode: c++ -*-   */
#ifndef korCOutputSC_h
#define korCOutputSC_h

// Includes

// Begin local includes
#include <dbcOldClassVersion.h>



class korCOutput_302: public dbcOldClassVersion
{
    void InitializeMetadata(clsClassRegistrar& reg);
    void SchemaChanges(dbcDatabaseConverter&);
};


class korCOutput_310: public dbcOldClassVersion
{
  public:

    void InitializeMetadata(clsClassRegistrar& reg);
    void SchemaChanges(dbcDatabaseConverter&);
};


class korCOutputState_302: public dbcOldClassVersion
{
public:
    void InitializeMetadata(clsClassRegistrar& reg);
    void SchemaChanges(dbcDatabaseConverter&);
};

class korCOutput_422: public dbcOldClassVersion
{
  public:

    void InitializeMetadata(clsClassRegistrar& reg);
    void SchemaChanges(dbcDatabaseConverter&);
};

class korCOutput_860: public dbcOldClassVersion
{
  public:

    void InitializeMetadata(clsClassRegistrar& reg);
    void SchemaChanges(dbcDatabaseConverter&);
};

class korCOutput_1049: public dbcOldClassVersion
{
  public:

    void InitializeMetadata(clsClassRegistrar& reg);
    void SchemaChanges(dbcDatabaseConverter&);
};

class korCOutput_1224: public dbcOldClassVersion
{
  public:

    void InitializeMetadata(clsClassRegistrar& reg);
    void SchemaChanges(dbcDatabaseConverter&);
};

#endif /* korCOutputSC_h */
