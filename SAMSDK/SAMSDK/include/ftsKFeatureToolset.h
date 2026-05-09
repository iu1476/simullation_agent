/* -*- mode: c++ -*- */
#ifndef ftsKFeatureToolset_h
#define ftsKFeatureToolset_h

//
// Begin Local Includes
//
#include <qglobal.h>

#include <omiSingleton.h>
#include <ftsKModeFactory.h>

//
// Constants
//

//
// Forward Declarations
//
class ftsKFeatureClient;
class ftsKPytModule;

//
// Class definition
//

class ftsKFeatureToolset : public omiSingleton<ftsKFeatureToolset>
{
	friend class omiSingleton<ftsKFeatureToolset>;
	ftsKFeatureToolset();

public:
	~ftsKFeatureToolset();

	// Set and Get Client
	void SetClient(ftsKFeatureClient* c) { client = c; }
	ftsKFeatureClient* Client() { return client; }

	// ModifyFeatID management
	void SetModifyFeatID(uint fid) { modifyFeatID = fid; }
	uint ModifyFeatID() const { return modifyFeatID; }

	// Get python and interface object
	ftsKPytModule* PytModule() { return pytModule; }

private:

	ftsKModeFactory factory; // toolset mode factory
	ftsKPytModule* pytModule; // python module
	ftsKFeatureClient* client; // Toolset client

	uint modifyFeatID; // ID of the feature being modified

};

#endif // #ifdef ftsKFeatureToolset_h