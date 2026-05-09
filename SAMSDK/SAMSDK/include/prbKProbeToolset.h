/* -*- mode: c++ -*- */
#ifndef prbKProbeToolset_h
#define prbKProbeToolset_h

//
// Begin Local Includes
//
#include <omiSingleton.h>

#include <prbKPytModule.h>
#include <prbCProbeOptionsCTX.h>
#include <prbCProbeReportCTX.h>

#include <odiKModelShortcut.h>
#include <odiKBaseInstanceShortcut.h>

#include <odiKModel.h>
#include <odiCEnums.h>
#include <utfResEnum.h>

#include <g3dPoint.h>

#include <cowList.h>
#include <cowListInt.h>
#include <cowListString.h>

#include <omuPrimType.h>

//
// SECTION: Forward Declarations
//

class modCMode;
class prbKSessionFragment;
class prbKModeFactory;

class prbKProbeToolsetClient;
typedef prbKProbeToolsetClient* prbKProbeToolsetClientP;
COWLIST_ITER_DECL(prbKProbeToolsetClientP, prbKProbeToolsetClientList);

//
// SECTION: Class definition
//

class prbKProbeToolset : public omiSingleton<prbKProbeToolset>
{
	friend class omiSingleton<prbKProbeToolset>;
	prbKProbeToolset();

public:
	~prbKProbeToolset();

	//
	// Get Python module of the toolset
	//
	pyoModule* PytModule() { return pytModule; }

	// Set and Get Client
	// This allows only one client at a time. This is correct since we can
	// only probe in a single (current ) viewport at a time
	bool SetClient(omuObjectToDisplayTypeEnm);
	void AddClient(prbKProbeToolsetClient* client);
	prbKProbeToolsetClient* GetClient(omuObjectToDisplayTypeEnm);
	prbKProbeToolsetClient* GetCurrentClient() const { return client; }
	void RemoveClient(prbKProbeToolsetClient* client);

	void ResetFieldModel();
	void ResetValues();
	void ObjectName(QString&);

	omuObjectToDisplayTypeEnm ProbeObject() const;

	odiKModelShortcut GetModel() const;

	void StepFrameLabel(QString&, QString&, QString&);
	void VariableLabel(QString&);
	const cowListString& CategorySectionPointList();
	const cowListInt& AvailableOutputPositions();

	void ReleaseMapId();
	void Refresh();
	void UpdateScene();
	void UpdateDMagSettings();
	void DisableProbe(bool);
	bool EnableProbe();
	int Probe(const g3dPoint& cursor);
	void ClearHighlights();
	void HighlightEntity(const odiKBaseInstanceShortcut& partInstanceSC,
		int id1,
		int id2 = -1);

	void Process(const odiKModelShortcut& modelSC,
		const QString& piName,
		int userLabel,
		odiKBaseInstanceShortcut& partInstanceSC,
		int& classId,
		int& elemId,
		int& nodeId);
	void UnMapId(int objId,
		const odiKModelShortcut& modelSC,
		odiKBaseInstanceShortcut& partInstanceSC,
		int& classId,
		int& elemId,
		int& nodeId);

	bool PrepareValue(cowListString&, int, const g3dPoint&);
	bool RecomputeTags(const cowListString&);

	void BaseCoordStr(const odiKBaseInstanceShortcut& partInstanceSC,
		int nodeId,
		QString&);
	void DefCoordStr(const odiKBaseInstanceShortcut& partInstanceSC,
		int nodeId,
		QString&);
	void ResultValueStr(const odiKBaseInstanceShortcut& partInstanceSC,
		int nodeId,
		bool reverseConn,
		QString&);
	void ResultValueStr(const odiKBaseInstanceShortcut& partInstanceSC,
		int classId,
		int elemId,
		QString&);

	int TupleSize() { return tupleSize; }

	const prbCProbeOptionsCTX& ConstProbeOptionsCTX() const { return options; }
	void SetProbeOptionsCTX(const prbCProbeOptionsCTX&);

	const prbCProbeOptionsCTX& ConstDefaultProbeOptionsCTX() const { return defOptions; }
	void SetDefaultProbeOptionsCTX(const prbCProbeOptionsCTX& ctx) { defOptions = ctx; }

	const prbCProbeReportCTX& ConstProbeReportCTX() const { return reportCTX; }
	void SetProbeReportCTX(const prbCProbeReportCTX&);

	const prbCProbeReportCTX& ConstDefaultProbeReportCTX() const { return defReportCTX; }
	void SetDefaultProbeReportCTX(const prbCProbeReportCTX& ctx) { defReportCTX = ctx; }

private:

	void RemoveAllClients();
	void SetTupleSize();
	void SetClientOutputPosition();
	bool SetClientFieldModel();

	// toolset client
	prbKProbeToolsetClient* client;
	prbKProbeToolsetClientList clientList;

	prbKSessionFragment* sessionFragment;
	prbKPytModule* pytModule; // python module
	prbKModeFactory* modeFactory;

	prbCProbeOptionsCTX options, defOptions;
	prbCProbeReportCTX reportCTX, defReportCTX;

	int tupleSize;
};

#endif // #ifdef prbKProbeToolset_h