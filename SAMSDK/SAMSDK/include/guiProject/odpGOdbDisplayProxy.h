/* -*- mode: c++ -*- */
#ifndef odpGOdbDisplayProxy_h
#define odpGOdbDisplayProxy_h

//
// Begin local includes
//
#include <sesGCurrentViewProxy.h>

#include <odiCStepFrameDesc.h>

#include <odiCVariableDesc.h>
#include <odiCVariableSelection.h>
#include <odpCEnums.h>
#include <colShared.h>
#include <colHandle.h>

//
// SECTION: Forward declarations
//

class odpGOdbFieldVarListProxy;

//
// SECTION: Class definition
//

class odpGOdbDisplayProxy : public qryGProxy, public colShared
{
public:
	odpGOdbDisplayProxy();
	~odpGOdbDisplayProxy();

	int CurrentViewport() const { return vpId; }
	const QString& CurrentViewportName() const { return vpName; }

	// Used to clients to ensure the query is current. This is
	// to ensure that a query hasn't fired before the viewport query.
	bool IsCurrentViewport();

	static void ViewportCB(
		void* clientData,
		bool val);

	// Access methods
	odiCStepFrameDescList GetFieldSteps();

	void GetFrame(int& currentStepIndex,
		int& currentFrameIndex,
		bool& userStep,
		QString& stepLabel,
		QString& frameLabel,
		bool reset = true);

	const odiCVariableDescList& GetFieldVariableDescList();

	odiCVariableSelection GetPrimaryVariable(bool reset = true);
	odiCVariableDesc GetPrimaryVariableDesc();
	QString GetPrimaryVariableLabel();
	cowListString GetAllPlyLabels();
	bool  GetFreeBodyOnOff();
	cowListString GetActiveFreeBodyNames();
	odiCVariableSelection GetSymbolVariable(bool reset = true);
	odiCVariableSelection GetStatusVariable();
	void  GetStatusValues(bool& useDeformed,
		bool& useStatus,
		bool& statusOnUndef,
		float& minVal, float& maxVal,
		bool& insideRange);
	odiCVariableSelection GetDeformedVariable(bool reset = true);

	bool GetComplexFlag();

	void GetHistoryVariableList(omuPrimTuple& retVal);
	void GetHistoryLegendList(omuPrimTuple& retVal);

	void GetElementSets(omuPrimTuple& retVal);
	void GetNodeSets(omuPrimTuple& retVal);
	void GetSurfaceSets(omuPrimTuple& retVal);

	QString GetOdbFileName(bool reset = true);
	QString GetCreateTime();
	QString GetModifyTime();

	bool FirstFrame(
		int& stepIndex,
		int& frameIndex,
		QString& userStep
	);

	bool PrevFrame(
		int& stepIndex,
		int& frameIndex,
		QString& userStep
	);

	bool NextFrame(
		int& stepIndex,
		int& frameIndex,
		QString& userStep
	);

	bool LastFrame(
		int& stepIndex,
		int& frameIndex,
		QString& userStep
	);

	// This will force reset query even viewID has not changed
	void ForceResetQuery();

	// Used when if only variable list changes to force a update
	void SetUserFieldDictChanged() { isUserFieldDictChanged = true; }

	// Utilities
	static QString OdbDisplayCommandPrefix();

protected:

	void ResetQuery(bool force = false);
	sesGCurrentViewProxy currentViewProxy; // 368
	int vpId; // 808, 202
	QString vpName; // 816, 102; 824, 103

	// variable description proxy and members for
	// update determination
	odpGOdbFieldVarListProxy* varDescProxy; // 832, 104
	QString prevVarDescOdbName; // 840, 105; 848, 106
	QString prevVarDescModTime; // 856, 107; 864, 108
	QString prevVarDescStepLabel; // 872, 109; 880, 110
	QString prevVarDescFrameLabel; // 888, 111; 896, 112
	int prevVarDescStepIdx; // 904, 226;
	int prevVarDescFrameIdx; // 908, 227
	bool isUserFieldDictChanged; // 912

private:
	// Copy constructor and operators with no definitions:
	odpGOdbDisplayProxy(const odpGOdbDisplayProxy&);
	odpGOdbDisplayProxy& operator=(const odpGOdbDisplayProxy&);
	int operator==(const odpGOdbDisplayProxy&) const;
	int operator!=(const odpGOdbDisplayProxy&) const;
};

//
// SECTION: colHandle template declarations
//
typedef colHandle<odpGOdbDisplayProxy> odpGOdbDisplayProxyHandle;

// uncomment if need be
bool operator == (const colHandle<odpGOdbDisplayProxy>& h1,
	const colHandle<odpGOdbDisplayProxy>& h2);
// uncomment if need be
bool operator != (const colHandle<odpGOdbDisplayProxy>& h1,
	const colHandle<odpGOdbDisplayProxy>& h2);
// uncomment if need be
bool operator <= (const colHandle<odpGOdbDisplayProxy>& h1,
	const colHandle<odpGOdbDisplayProxy>& h2);

#endif // #ifdef odpGOdbDisplayProxy_h