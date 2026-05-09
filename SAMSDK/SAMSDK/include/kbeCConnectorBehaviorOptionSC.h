/*   -*- mode: c++ -*-   */
#ifndef kbeCConnectorBehaviorOptionSC_h
#define kbeCConnectorBehaviorOptionSC_h

// Includes

// Begin local includes

#include <dbcOldClassVersion.h>
// Forward Declarations
class dbcRow;
class dbcTableRfm;

// Class definition

class kbeCConnectorBehaviorOption_453: public dbcOldClassVersion
{
public:

    static void Upgrade_move_components_811( 
	const dbcRow& oldR, dbcRow& newR, dbcTableRfm* inBeOptionTable);  
    // Database interface
    void InitializeMetadata(clsClassRegistrar& reg); 
    void SchemaChanges(dbcDatabaseConverter&);
};

#endif /* kbeCConnectorBehaviorOptionSC_h */
