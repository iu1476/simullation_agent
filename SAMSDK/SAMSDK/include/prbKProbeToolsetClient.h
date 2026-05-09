/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: prbKProbeToolsetClient.h
// 
// Description:
//
//
//

#ifndef prbKProbeToolsetClient_h
#define prbKProbeToolsetClient_h

//
// Begin Local Includes
//
#include <BasicConstants.h>
#include <prbCEnums.h>
#include <odiCEnums.h>
#include <utfResEnum.h>

#include <g3dPoint.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <omuPrimType.h>
#include <omuPrimTuple.h>

#include <prbKProbeData.h>

class dgbKDisplayGroup;
class odmModel;
class odmInstance;
//
// SECTION: Class definition
//

class prbKProbeToolsetClient
{
public:
	prbKProbeToolsetClient(omuObjectToDisplayTypeEnm object);
	virtual ~prbKProbeToolsetClient();

	omuObjectToDisplayTypeEnm ProbeObject() const { return probeObject; }

	virtual const odmModel* GetModel() const;

	virtual bool DisplayOn() = 0;
	virtual void ReleaseMapId() = 0;
	virtual void Refresh() = 0;
	virtual void UpdateScene() = 0;
	virtual void UpdateDMagSettings();
	virtual void DisableProbe(bool) = 0;
	virtual bool EnableProbe() = 0;
	virtual int Probe(const g3dPoint&) = 0;
	virtual void ClearHighlights() = 0;

	virtual void HighlightEntity(
		const odmInstance*,
		int id1,
		int id2
	);

	virtual void AnnotateProbe(
		int,
		int,
		const odmInstance*,
		int,
		int,
		cowListString
	);

	virtual dgbKDisplayGroup* ProcessDisplayGroup(
		const odmModel*,
		const QString&,
		prbCProbeEntityEnm,
		prbKProbeDataMap
	);

	virtual void UnMapId(
		int objId,
		const odmModel* model,
		int& instId,
		int& classId,
		int& elemId,
		int& nodeId
	);

	virtual bool PrepareXyValue(cowListString&,
		int,
		const g3dPoint&,
		bool);
	virtual bool RecomputeTags(const cowListString&);

	virtual void BaseCoordStr(
		const odmInstance* instance,
		int nodeId,
		QString&
	);

	virtual void DefCoordStr(
		const odmInstance* instance,
		int nodeId,
		QString&
	);

	virtual void ResultValueStr(
		const odmInstance* instance,
		int nodeId,
		bool,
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

	virtual int NumVariables(
		prbCOutputCompTypeEnm,
		cowListString&
	);

	virtual void SetOutputPosition(resOutputPositionEnm);
	virtual void SetOutputCompType(prbCOutputCompTypeEnm);
	virtual bool SetFieldModel();
	virtual void ResetFieldModel();
	virtual void ObjectName(QString&) = 0;
	virtual void StepFrameLabel(QString&, QString&, QString&);
	virtual void VariableLabels(omuPrimTuple*&, prbCOutputCompTypeEnm);
	virtual const cowListString& CategorySectionPointList();

	virtual void ComputeAvailableOutputPositions(bool);
	const cowListInt& GetAvailableOutputPositions() const { return availableOutputPositions; }

	virtual resDataTypeEnm GetOutputDataType();

protected:

	cowListString categorySectionPtList;// 8
	cowListInt availableOutputPositions; //40

private:

	omuObjectToDisplayTypeEnm probeObject;//72
};

#endif // #ifdef prbKProbeToolsetClient_h