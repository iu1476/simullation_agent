#ifndef odpKInstance_h
#define odpKInstance_h

#include <odmInstance.h>

class odiKBaseInstance;
class odpKVectorSet;

class odpKInstance : public odmInstance
{
public:
	odpKInstance(
		odmModel* model,
		const odiKBaseInstance& instance,
		const QString& path,
		const QString& name,
		int idx,
		int sectorIdx,
		bool isAssyInstance,
		const odmInstance* refrence,
		odmMesh* mesh,
		const g3dXForm& xform,
		bool,
		bool isAssy,
		int numSectAssign
	);
	virtual ~odpKInstance();

public:
	const odiKBaseInstance& baseInstance() const { return m_instance; }

public:
	virtual void extractInstRegion(bmeFEMNodeList**, bmeFEMElemList**) const;

public:
	virtual void readSectAssign();
	virtual void readBeamOrient();

public:
	virtual int createSteps();

public:
	void loadOrigCoords();

private:
	const odiKBaseInstance& m_instance; // 544, 68
	odpKVectorSet* m_origCoords; // 552, 69
};

#endif