/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: visKOdbToolsetClient.h
// 
// Description:
//

#ifndef visKOdbToolsetClient_h
#define visKOdbToolsetClient_h

//
// Begin Local Includes
//
#include <odpKOdbToolsetClient.h>

//
// SECTION: Forward Declarations
//
class odpCBasicOptionsCTX;
class smgScene;

//
// SECTION: Class definition
//

class visKOdbToolsetClient : public odpKOdbToolsetClient
{
public:
	visKOdbToolsetClient();
	virtual ~visKOdbToolsetClient();

	// Inherited methods
	virtual void RespondToOpenOdb(const QString& fileName);
	virtual void RespondToCloseOdb(const QString& fileName);
	virtual void RespondToUpdateOdb(const QString& fileName);
	virtual void RespondToActiveFramesChange(const QString& fileName);
	virtual void UpdateScene();
	virtual void UpdateSceneForDatum(bool edit, const QString& name);
	virtual void UpdateSceneForDeleteDatum(const QString& name);

	virtual const odmModel* SceneModel(smgScene*);

	virtual void SetDefaultBasicOptionsCTX(
		const odpCBasicOptionsCTX& defaultCTX);

	virtual void BasicOptionsChanged(smgScene*);

	virtual const odpCBasicOptionsCTX& ConstBasicOptionsCTX(smgScene*) const;

	virtual void SetBasicOptionsCTX(smgScene*,
		const odpCBasicOptionsCTX& basicOptionsCTX);

	virtual void ResetFieldModel(smgScene*);

	virtual void UpdateModel();

	virtual omuPrimitive* extractData(const diaAttempt&, omuArguments&);
	virtual omuPrimitive* extractContactData(const diaAttempt&, omuArguments&);
	virtual omuPrimitive* extractStepData(const diaStep&, omuArguments&);

private:
};

#endif // #ifdef visKOdbToolsetClient_h