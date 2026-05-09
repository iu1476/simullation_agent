#ifndef kerPyAbaBuiltIn_h
#define kerPyAbaBuiltIn_h

//
// Begin Local Includes
//
#include <pyoModule.h>
#include <basMdbIntObj.h>
#include <omiSingleton.h>
#include <QString>
//
// Forward Declarations
//
class omuPrimitive;
class omuArguments;
class omuPrimTuple;
class basMdbIntObj;
class pyoCatalogObject;


int CallImportModule(const char*);
//
// Class definition
//

class kerPySAMBuiltIn : public pyoModule
{
public:
	// Constructors, Destructor

	kerPySAMBuiltIn(bool guiAttached);
	~kerPySAMBuiltIn();

	virtual void DefineConstants();

	omuPrimitive* samMdb(omuArguments&);
	omuPrimitive* samOpenMdb(omuArguments&);
	omuPrimitive* samPrint(omuArguments&);

	void samImportModule(char*);

	//  nedded to support cow_List of omu primitive cows
	virtual omuPrimitive* Copy() const;

	void Close();

	//Added to solve dependency problem between bas and mdu facilities
	void RegisterCall(FuncPtr);
	bool deleteRecoverFile;

private:
	static void NewModuleCall();
	QString ResetDisplayedObject();
	basMdbIntObj mdb;
	bool guiAttached;
};

#endif