/*   -*- mode: c++ -*-   */
#ifndef kloCShellEdgeLoadSC_h
#define kloCShellEdgeLoadSC_h


// Includes

// Begin local includes

#include <dbcOldClassVersion.h>
// Class definition

class kloCShellEdgeLoad_409: public dbcOldClassVersion
{
  public:
      
public: // Database interface
    void InitializeMetadata(clsClassRegistrar& reg);
    void SchemaChanges(dbcDatabaseConverter&);
};



#endif /* kloCShellEdgeLoadSC_h */
