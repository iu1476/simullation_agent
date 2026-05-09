/* -*- mode: c++ -*- */
#ifndef odpKOdbToolsetClient_h
#define odpKOdbToolsetClient_h

//
// Begin Local Includes
//
#include <BasicConstants.h>
#include <cowListString.h>
#include <cowListInt.h>

//
// SECTION: Forward Declarations
//
class odpCBasicOptionsCTX;
class smgScene;
class diaAttempt;
class diaStep;
class omuPrimitive;
class omuArguments;
class odmModel;

//
// SECTION: Class definition
//

class odpKOdbToolsetClient
{
public:
	odpKOdbToolsetClient();
	virtual ~odpKOdbToolsetClient();

	// Used to keep track of individual clients in a client list.
	void SetClientId(const uint id) { clientId = id; }
	uint ClientId() const { return clientId; }

	virtual void RespondToOpenOdb(const QString& fileName) = 0;
	virtual void RespondToCloseOdb(const QString& fileName) = 0;
	virtual void RespondToUpdateOdb(const QString& fileName) = 0;
	virtual void RespondToActiveFramesChange(const QString& fileName);
	virtual void UpdateScene();
	virtual void UpdateSceneForDatum(bool edit, const QString& name);
	virtual void UpdateSceneForDeleteDatum(const QString& name);

	virtual const odmModel* SceneModel(smgScene*) = 0;

	virtual void SetDefaultBasicOptionsCTX(const odpCBasicOptionsCTX& defaultCTX) = 0;
	virtual void BasicOptionsChanged(smgScene*) = 0;

	virtual const odpCBasicOptionsCTX& ConstBasicOptionsCTX(smgScene*) const = 0;
	virtual void SetBasicOptionsCTX(smgScene*,
		const odpCBasicOptionsCTX& basicOptionsCTX) = 0;

	virtual void ResetFieldModel(smgScene*);

	// used to update the odb
	virtual void UpdateModel();

	virtual omuPrimitive* extractData(const diaAttempt&, omuArguments&);
	virtual omuPrimitive* extractContactData(const diaAttempt&, omuArguments&);
	virtual omuPrimitive* extractStepData(const diaStep&, omuArguments&);

private:
	uint clientId;
};

#endif // #ifdef odpKOdbToolsetClient_h