#ifndef resHistoryStep_h
#define resHistoryStep_h

// Begin local includes
#include <clsIntCOW.h>
#include <resFrameContainerShortcut.h>
#include <resHistoryContainer.h>
#include <resHistoryClockContainer.h>
#include <resHistoryClockShortcut.h>
#include <utfResEnum.h>
#include <rgnCSetDataShortcut.h>
#include <odiKElementClassShortcut.h>
#include <odiKBaseInstanceShortcut.h>
#include <odiKAssemblyShortcut.h>
#include <resVariableDescription.h>
#include <cowListFloat.h>
#include <cowListDouble.h>
#include <resHistFloat.h>
#include <resHistDouble.h>

#include <typTypeTag.h>

#include <cowCOW.h>
#include <resTreeInt1DArrayListInt.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Forward declarations
class ddrDdb;
template <class A, class B> class mdlContainer;
typedef mdlContainer<QString, ddrDdb> ddrDdbContainer;

class resHistoryStep
{
public:
	resHistoryStep(const resFrameContainerShortcut frameMap);

	resHistoryStep();

	int GetTimeStamp() const { return timeStamp; }

	int GetNumHistory() const { return historyMap.Size(); }

	int GetNumClocks() const { return clockList.Size(); }

	int CreateClock();

	resHistoryClock& GetClock(int clockIndex);
	const resHistoryClock& ConstGetClock(int clockIndex) const;

	resHistoryClockContainer& GetClock() { return clockList; }
	const resHistoryClockContainer& ConstGetClock() const { return clockList; }

	resHistoryContainer& GetHistory() { return historyMap; }
	const resHistoryContainer& ConstGetHistory() const { return historyMap; }

	// For element integration pt/element nodal history
	int CreateFloatHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		int locationIndex,
		const odiKBaseInstanceShortcut part,
		const odiKElementClassShortcut elemClass,
		const QString& varLabel,
		const QString& varDescription,
		int elemNum,
		const rgnCSetDataShortcut set,
		int integPtNum
	);

	int CreateFloatHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		int locationIndex,
		const odiKAssemblyShortcut assembly,
		const odiKElementClassShortcut elemClass,
		const QString& varLabel,
		const QString& varDescription,
		int elemNum,
		const rgnCSetDataShortcut set,
		int integPtNum
	);

	// Tracer particle history
	int CreateFloatHistory(ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		int tracerId,
		const odiKBaseInstanceShortcut instance,
		const odiKElementClassShortcut tracerClass,
		const odiKElementClassShortcut aleClass,
		const QString& varLabel,
		const QString& varDesc,
		const rgnCSetDataShortcut set,
		int integPtNum);

	// For nodal history
	int CreateFloatHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKBaseInstanceShortcut part,
		const QString& varLabel,
		const QString& varDescription,
		int nodeNum,
		const rgnCSetDataShortcut set
	);

	// For assembly level nodal history
	int CreateFloatHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKAssemblyShortcut assembly,
		const QString& varLabel,
		const QString& varDescription,
		int nodeNum,
		const rgnCSetDataShortcut set
	);

	// For element face history
	int CreateFloatHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKBaseInstanceShortcut partInstance,
		const odiKElementClassShortcut elemClass,
		const QString& varLabel,
		const QString& varDescription,
		int elemNum,
		int faceId,
		const rgnCSetDataShortcut set
	);

	// For element face integration point history
	int CreateFloatHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKBaseInstanceShortcut partInstance,
		const odiKElementClassShortcut elemClass,
		const QString& varLabel,
		const QString& varDescription,
		int elemNum,
		int faceId,
		const rgnCSetDataShortcut set,
		int integPtNum
	);

	// For element centroid/whole element history
	int CreateFloatHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKBaseInstanceShortcut part,
		const odiKElementClassShortcut elemClass,
		const QString& varLabel,
		const QString& varDescription,
		int elemNum,
		const rgnCSetDataShortcut set
	);

	// For assembly level whole element history
	int CreateFloatHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKAssemblyShortcut assembly,
		const odiKElementClassShortcut elemClass,
		const QString& varLabel,
		const QString& varDescription,
		int elemNum,
		const rgnCSetDataShortcut set
	);

	// For whole part history
	int CreateFloatHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKBaseInstanceShortcut part,
		const QString& varLabel,
		const QString& varDescription
	);

	// For whole region history
	int CreateFloatHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKBaseInstanceShortcut instance,
		const QString& varLabel,
		const QString& varDescription,
		const rgnCSetDataShortcut set
	);

	int CreateFloatHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKAssemblyShortcut assembly,
		const QString& varLabel,
		const QString& varDescription,
		const rgnCSetDataShortcut set
	);

	// For whole model history
	int CreateFloatHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const QString& varLabel,
		const QString& varDescription
	);

	// For element integration pt/element nodal history
	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		int locationIndex,
		const odiKBaseInstanceShortcut part,
		const odiKElementClassShortcut elemClass,
		const QString& varLabel,
		const QString& varDescription,
		int elemNum,
		const rgnCSetDataShortcut set,
		int integPtNum
	);

	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		int locationIndex,
		const odiKAssemblyShortcut assembly,
		const odiKElementClassShortcut elemClass,
		const QString& varLabel,
		const QString& varDescription,
		int elemNum,
		const rgnCSetDataShortcut set,
		int integPtNum
	);

	// Tracer particle history
	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		int tracerId,
		const odiKBaseInstanceShortcut instance,
		const odiKElementClassShortcut tracerClass,
		const odiKElementClassShortcut aleClass,
		const QString& varLabel,
		const QString& varDesc,
		const rgnCSetDataShortcut set,
		int integPtNum
	);

	// For nodal history
	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKBaseInstanceShortcut partInstance,
		const QString& varLabel,
		const QString& varDescription,
		int nodeNum,
		const rgnCSetDataShortcut set
	);

	// For assembly level nodal history
	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKAssemblyShortcut assembly,
		const QString& varLabel,
		const QString& varDescription,
		int nodeNum,
		const rgnCSetDataShortcut set
	);

	// For element centroid/whole element history
	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKBaseInstanceShortcut part,
		const odiKElementClassShortcut elemClass,
		const QString& varLabel,
		const QString& varDescription,
		int elemNum,
		const rgnCSetDataShortcut set
	);

	// For assembly level whole element history
	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKAssemblyShortcut assembly,
		const odiKElementClassShortcut elemClass,
		const QString& varLabel,
		const QString& varDescription,
		int elemNum,
		const rgnCSetDataShortcut set
	);

	// For element face history
	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKBaseInstanceShortcut part,
		const odiKElementClassShortcut elemClass,
		const QString& varLabel,
		const QString& varDescription,
		int elemNum,
		int faceId,
		const rgnCSetDataShortcut set
	);

	// For element face integration point history
	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKBaseInstanceShortcut part,
		const odiKElementClassShortcut elemClass,
		const QString& varLabel,
		const QString& varDescription,
		int elemNum,
		int faceId,
		const rgnCSetDataShortcut set,
		int integPtNum
	);

	// For whole part history
	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKBaseInstanceShortcut part,
		const QString& varLabel,
		const QString& varDescription
	);

	// For whole region history
	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKBaseInstanceShortcut instance,
		const QString& varLabel,
		const QString& varDescription,
		const rgnCSetDataShortcut set
	);

	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const odiKAssemblyShortcut assembly,
		const QString& varLabel,
		const QString& varDescription,
		const rgnCSetDataShortcut set
	);

	// For whole model history
	int CreateDoubleHistory(
		ddrDdbContainer& ddbCont,
		resHistoryClockShortcut clock,
		resOutputPositionEnm type,
		const QString& varLabel,
		const QString& varDescription
	);

	resHistFloat& GetFloatHistory(int index);
	const resHistFloat& ConstGetFloatHistory(int index) const;

	resHistDouble& GetDoubleHistory(int index);
	const resHistDouble& ConstGetDoubleHistory(int index) const;

	// Integration point/ element nodal history from field
	resHistFloat* HistoryFromField(const QString& varLabel,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut part,
		const odiKElementClassShortcut elClass,
		int locationIndex,
		int elementIndex,
		int integPtIndex) const
	{
		return 0;
	}

	// Unique nodal history from field
	resHistFloat* HistoryFromField(const QString& varLabel,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut part,
		int nodeIndex) const
	{
		return 0;
	}

	// Element face history from field
	resHistFloat* HistoryFromField(const QString& varLabel,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut part,
		const odiKElementClassShortcut elClass,
		int elementIndex,
		int faceIndex) const
	{
		return 0;
	}

	// Element centroid/whole element history from field
	resHistFloat* HistoryFromField(const QString& varLabel,
		resOutputPositionEnm position,
		const odiKBaseInstanceShortcut part,
		const odiKElementClassShortcut elClass,
		int elementIndex) const
	{
		return 0;
	}

	void AppendTimeData(int clockIndex, float time);
	void AppendTimeData(int clockIndex, double time);
	void AppendHistoryData(int histIndex, float data, ddrDdbContainer& ddbCont);
	void AppendHistoryData(int histIndex, double data, ddrDdbContainer& ddbCont);

	void SetFrameMap(resFrameContainerShortcut map) { frameMap = map; }

	void SetPair(int, resPairEnm p);
	void SetFilterName(int, const QString& filter);

	void ReadHistoryTimeAndData(int index, cowListFloat& data, cowListFloat& time) const;
	void ReadHistoryTimeAndData(int index, cowListDouble& data, cowListFloat& time) const;

	const resTreeInt1DArrayListInt& ClockMap() const { return clockHistMap; }

	virtual resHistoryStep* Copy() const;

	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

	void HistID(int*, const resHistory& hist);
	QString HistTitle(int*, const resHistory& hist);
	bool HasPair() const { return hasPair; }

public: // Database interface
	resHistoryStep(const clsReadVisitor& rv);
	static void* Ctor(clsReadVisitor& rv);
	static void Dtor(clsIntCOW* cow);
	static void InitializeMetadata(clsClassRegistrar& reg);
	virtual void DBWrite(const clsWriteVisitor& wv) const;


private:
	resFrameContainerShortcut frameMap; // 8
	resHistoryContainer historyMap; // 40
	resVariableDescriptionMap varDescMap; // 120
	resHistoryClockContainer clockList; // 200
	resTreeInt1DArrayListInt clockHistMap; // 280
	int timeStamp; // 360, 90
	bool hasPair; // 364
	clsUid m_ClsUid; // 368
};

COWCOW2_DECL(resHistoryStep, cowVirtual);

#endif