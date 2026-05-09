/* -*- mode: c++ -*- */
#ifndef dgtKDGToolset_h
#define dgtKDGToolset_h

//
// Begin Local Includes
//
#include <omiSingleton.h>

#include <dgtKPytModule.h>
#include <dgtKModeFactory.h>

//
// SECTION: Forward Declarations
//
class modCMode;
class dgtKDGVarResultExtractor;
class dgbKToolsetClient;
class odmModel;
//
// SECTION: Class definition
//

class dgtKDGToolset : public omiSingleton<dgtKDGToolset>
{
	friend class omiSingleton<dgtKDGToolset>;
	dgtKDGToolset();

public:
	~dgtKDGToolset();

	// Add/remove clients. Return code indicates success/failure.
	bool AddClient(dgbKToolsetClient* client);

	dgbKToolsetClient* GetClient();
	bool RemoveClient();

	//
	// Get Python module of the toolset
	//
	pyoModule* PytModule() { return pytModule; }

	// Access the current variable result extractor object
	dgtKDGVarResultExtractor* VariableResultExtractor()
	{
		return varResExtractor;
	}

	// Set the current variable result extractor object
	void SetVariableResultExtractor(dgtKDGVarResultExtractor* resExtract)
	{
		varResExtractor = resExtract;
	}

	const odmModel* GetCurrentModel() const;

private:

	dgtKPytModule* pytModule; // 0, 0 python module
	dgtKModeFactory factory; // 8, 1

	// the current variable 
	// result extractor
	dgtKDGVarResultExtractor* varResExtractor; // 16, 2

};

#endif // #ifdef dgtKDGToolset_h