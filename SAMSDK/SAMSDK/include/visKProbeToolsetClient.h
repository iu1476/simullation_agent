/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: visKProbeToolsetClient.h
// 
// Description:
//

#ifndef visKProbeToolsetClient_h
#define visKProbeToolsetClient_h

//
// Begin Local Includes
//
#include <prbKProbeToolsetClient.h>
#include <visCEnums.h>

#include <bmeFEMConnect.h>

//
// SECTION: Forward Declarations
//

class visKScene;
class odmVariable;
class odmValues;

typedef void (*QueryFieldResetCB) (void*);

//
// SECTION: Class definition
//

class visKProbeToolsetClient : public prbKProbeToolsetClient
{
public:
	visKProbeToolsetClient();
	virtual ~visKProbeToolsetClient();

	// Inherited methods
	const odmModel* GetModel() const;

	bool DisplayOn();
	void ReleaseMapId();
	void Refresh();
	void UpdateScene();
	void UpdateDMagSettings();
	void DisableProbe(bool);
	bool EnableProbe();
	int Probe(const g3dPoint& cursor);
	void ClearHighlights();
	void HighlightEntity(
		const odmInstance* pi,
		int id1,
		int id2 = -1
	);

	void UnMapId(int objId,
		const odmModel* model,
		int& instId,
		int& classId,
		int& elemId,
		int& nodeId
	);

	virtual void BaseCoordStr(
		const odmInstance* instance,
		int nodeId,
		QString& retVal
	);

	virtual void DefCoordStr(
		const odmInstance* instance,
		int nodeId,
		QString& retVal
	);

	virtual void ResultValueStr(
		const odmInstance* instance,
		int nodeId,
		bool reverseConn,
		cowListString&,
		const cowListString&
	);

	virtual void ResultValueStr(
		const odmInstance* instance,
		int classId,
		int elemId,
		cowListString&,
		const cowListString&
	);

	void ResultValueStrForQuery(
		const odmInstance* instance,
		int classId,
		int elemId,
		resOutputPositionEnm outputPos,
		cowListString&,
		const cowListString&,
		prbCOutputCompTypeEnm
	);

	void SetOutputPosition(resOutputPositionEnm value);
	void SetOutputCompType(prbCOutputCompTypeEnm value);
	bool SetFieldModelForQuery(
		resOutputPositionEnm pos,
		prbCOutputCompTypeEnm comp
	);
	void ResetFieldModel();

	void SetQueryFieldResetCB(void* client, QueryFieldResetCB cb)
	{
		queryClient = client; queryResetCB = cb;
	}
	void UnsetQueryFieldResetCB() { queryClient = 0; queryResetCB = NULL; }

	virtual void ObjectName(QString&);
	virtual void StepFrameLabel(QString&, QString&, QString&);
	virtual void VariableLabels(omuPrimTuple*&, prbCOutputCompTypeEnm);
	const cowListString& CategorySectionPointList();

	void ComputeAvailableOutputPositions(bool);

private:
	void UpdateSectionPtInfo(resOutputPositionEnm pos);
	void GetLocationToPrint(resOutputPositionEnm pos,
		const QString&, QString&);
	void GetCoord(
		const odmInstance* instance,
		int nodeId,
		bool useUndeformed,
		QString& retVal
	);
	bool CheckOutputDataType(resDataTypeEnm dataType);
	bool CompatibleOutputPosition(resOutputPositionEnm origOutPos,
		resOutputPositionEnm destOutPos);

	static void appendValues(const odmVariable& probeVar,
		QString& retVal,
		const odmValues& values,
		int numVals = -1);

	static void appendValues(const odmVariable& probeVar,
		QString& retVal,
		const cowListString& values,
		int numVals = -1);

	bool SetFieldModel();

	// dmag settings
	g3dVector dMagScale; // 80, 20; 84, 21; 88, 22
	resOutputPositionEnm outputPosition; // 92, 23
	prbCOutputCompTypeEnm outputCompType; // 92, 23
	visKScene* prevHighlightedScn; // 104, 13

	cowListString locationSectionPtList; // 112
	uint holderSize; // 144, 36
	ElementNode* elemNodeHolder; // 152, 19

	void* queryClient; // 160, 20
	QueryFieldResetCB queryResetCB; // 168, 21
};

#endif // #ifdef visKProbeToolsetClient_h