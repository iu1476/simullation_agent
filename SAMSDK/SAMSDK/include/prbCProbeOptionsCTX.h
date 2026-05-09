/* -*- mode: c++ -*- */
#ifndef prbCProbeOptionsCTX_h
#define prbCProbeOptionsCTX_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <prbCEnums.h>
#include <odiCEnums.h>
#include <utfResEnum.h>

#include <cowListString.h>

//
// Forward declarations
//

//
// SECTION: Class definition for prbGProbeOptionsCTX
//

class prbCProbeOptionsCTX
{
public:
	// Constructors/destructor
	prbCProbeOptionsCTX();
	prbCProbeOptionsCTX(const prbCProbeOptionsCTX&);
	~prbCProbeOptionsCTX();

	// Operators
	bool operator == (const prbCProbeOptionsCTX&) const;
	bool operator != (const prbCProbeOptionsCTX&) const;
	prbCProbeOptionsCTX& operator = (const prbCProbeOptionsCTX&);

	void BuildHeader(cowListString&, const QString&);
	void BuildSortHeader(cowListString&, const QString&);

	// Set methods
	void SetInitialized() { initialized = true; }

	void SetProbeEntity(prbCProbeEntityEnm value) { probeEntity = value; }
	void SetOutputPos(resOutputPositionEnm value);

	void SetPartInstance(bool value) { partInstance = value; }

	void SetElementId(bool value) { elementId = value; }
	void SetElementType(bool value) { elementType = value; }
	void SetElementConn(bool value) { elementConn = value; }
	void SetElemFieldResults(bool value) { elemFieldResults = value; }

	void SetNodeId(bool value) { nodeId = value; }
	void SetBaseCoor(bool value) { baseCoor = value; }
	void SetDeformedCoor(bool value) { deformedCoor = value; }
	void SetAttachedElems(bool value) { attachedElems = value; }
	void SetNodeFieldResults(bool value) { nodeFieldResults = value; }

	void SetResultsAvailable(bool value) { resultsAvailable = value; }

	void SetLegend(bool value) { legend = value; }
	void SetXCoorValue(bool value) { xValue = value; }
	void SetYCoorValue(bool value) { yValue = value; }
	void SetSeqId(bool value) { seqId = value; }

	void SetInterpolateXy(bool value) { interpolateXy = value; }

	// Get methods
	bool Initialized() const { return initialized; }

	prbCProbeEntityEnm ProbeEntity() const { return probeEntity; }
	resOutputPositionEnm OutputPos() const { return outputPos; }

	bool PartInstance() const { return partInstance; }

	bool ElementId() const { return elementId; }
	bool ElementType() const { return elementType; }
	bool ElementConn() const { return elementConn; }
	bool ElemFieldResults() const { return elemFieldResults; }

	bool NodeId() const { return nodeId; }
	bool BaseCoor() const { return baseCoor; }
	bool DeformedCoor() const { return deformedCoor; }
	bool AttachedElems() const { return attachedElems; }
	bool NodeFieldResults() const { return nodeFieldResults; }

	bool ResultsAvailable() const { return resultsAvailable; }

	bool Legend() const { return legend; }
	bool GetXCoorValue() const { return xValue; }
	bool GetYCoorValue() const { return yValue; }
	bool SeqId() const { return seqId; }

	bool InterpolateXy() const { return interpolateXy; }

private:
	bool initialized;

	prbCProbeEntityEnm probeEntity;
	resOutputPositionEnm outputPos;

	bool partInstance;
	bool elementId, elementType, elementConn, elemFieldResults;
	bool nodeId, baseCoor, deformedCoor, attachedElems, nodeFieldResults;
	bool resultsAvailable;

	bool legend, xValue, yValue, seqId;
	bool interpolateXy;
};

#endif // #ifdef prbCProbeOptionsCTX_h