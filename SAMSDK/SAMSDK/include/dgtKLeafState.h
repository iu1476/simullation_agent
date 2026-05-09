/* -*- mode: c++ -*- */
#ifndef dgtKLeafStateh
#define dgtKLeafStateh

//
// Begin local includes
//
#include <expLeafState.h>
#include <expKnot.h>
#include <expEnums.h>

#include <cowListString.h>
#include <bmeFEMElemList.h>
#include <bmeFEMNodeList.h>

//
// SECTION: Forward declarations
//
class dgtKLeaf;
class odiKPartInstance;
class odiKMesh;
class bmeFEMFaceList;
class bmeFEMEdgeList;
class rgnCSetData;
class odmModel;
class odmInstance;

//
// SECTION: Class definition
//

class dgtKLeafState : public expLeafState
{
public:
	enum dgtKVarResErrorEnm
	{
		dgtK_ElemVarResError,
		dgtK_SurfVarResError,
		dgtK_GenVarResError,
		dgtK_NoVarResError
	};

	dgtKLeafState(
		const odmModel* model,
		int pagenum,
		bool processCsys,
		bool 
	);
	virtual ~dgtKLeafState();

	const odmModel* ConstModel() const;
	const odmInstance* ConstInstance() const;

	// Initializes only the display portion. Leaf storage is
	// allocated as needed.
	void InitDisplay();

	const bmeFEMElemList* DisplayElement() const { return displayElement; }
	const bmeFEMNodeList* DisplayNode() const { return displayNode; }
	const bmeFEMFaceList* DisplaySurfFacet() const { return displaySurfFacet; }
	const bmeFEMEdgeList* DisplaySurfEdge() const { return displaySurfEdge; }
	const bmeFEMNodeList* DisplaySurfNode() const { return displaySurfNode; }
	const omiBlkBitVect* DisplayDatumOdb() const { return displayDatumOdb; }
	const omiBlkBitVect* DisplayDatumUser() const { return displayDatumUser; }
	const omiBlkBitVect* DisplayConstraint() const { return displayConstraint; }

	const bmeFEMElemList* ActiveElement() const { return activeElement; }

	virtual void InitLeafNode(bool init);
	virtual void InitLeafElement(bool init);
	virtual void InitLeafSurface(bool init, expActionEnm action);
	virtual void InitLeafDatum(bool init);

	void AddDisplayNode(const bmeFEMNodeList& copy);
	void RemoveDisplayElementClass(int classIdx);

	// called from dgtKModelNodeLabelLeaf, dgtKPartNodeLabelLeaf,
	// dgtKPartNodeSetLeaf
	void AddLeafNode(int nodeIndex) { leafNode->SetBit(nodeIndex); }
	void AddLeafNodeList(const omiBlkBitVect& nlist)
	{
		(*leafNode).omiBlkBitVect::operator|=(nlist);
	}

	// called from dgtKElemVarRangeLeaf, dgtKModelElemLabelLeaf,
	// dgtKPartElemLabelLeaf, dgtKPartElemSetLeaf
	void AddLeafElement(int elemIndex) { leafElement->SetBit(elemIndex); }
	void RemoveLeafElement(int elemIndex) { leafElement->UnsetBit(elemIndex); }
	void AddLeafElementList(const omiBlkBitVect& elist)
	{
		(*leafElement).omiBlkBitVect::operator|=(elist);
	}
	void AddLeafSurfFacet(int clsIdx, int elmIdx, int faceIdx);
	void AddLeafSurfEdge(int clsIdx, int elmIdx, int edgeIdx);

	bmeFEMFaceList* LeafSurfFacet() { return leafSurfFacet; }
	bmeFEMEdgeList* LeafSurfEdge() { return leafSurfEdge; }

	// called from dgtKPartInstanceLeaf
	void AddLeafNode();
	void AddLeafElement();

	// called from dgtKModelNodeLabelLeaf, dgtKPartNodeLabelLeaf,
	// dgtKPartNodeSetLeaf, dgtKPartInstanceLeaf
	void RemoveLeafNode();

	// called from dgtKElemVarRangeLeaf, dgtKModelElemLabelLeaf,
	// dgtKPartElemLabelLeaf, dgtKPartElemSetLeaf, dgtKPartInstanceLeaf
	void RemoveLeafElement();

	void AddAssocElements();

	void BustSurfaceEntities(const rgnCSetData& setObj);

	virtual void ProcessDisplayGroupLeaf(const cowListString&);
	void ProcessDatumLeaf(const cowListString&, bool isUser);
	void UpdateDatumBits();

	///////////////////////////////
	virtual void IntegrateNodeResults(expActionEnm action);
	virtual void IntegrateElementResults(expActionEnm action);
	virtual void IntegrateSurfaceResults(expActionEnm action);
	virtual void IntegrateDatumsResults(expActionEnm action);

	// Methods for invalid labels gathering during expression tree
	// processing.
	void AddInvalidElementLabel(QString invalidLabel);
	void AddInvalidNodeLabel(QString invalidLabel);
	void AddInvalidElementSetLabel(QString invalidLabel);
	void AddInvalidNodeSetLabel(QString invalidLabel);
	void AddInvalidSurfaceSetLabel(QString invalidLabel);
	void SetInvalidVarResLeaf(dgtKVarResErrorEnm val) { invalidVarResLeaf = val; }
	void SetInvalidModelForPick() { invalidModelForPick = true; }

	// Method for issuing invalid leafs warning resulting
	// from expression tree processing.
	void WarnInvalidLeafs(const QString& name = "");

	virtual void ResetProcessResults();
	virtual void DetermineActiveEntities();

	bool ProcessCsys() const { return m_processCsys; }

private:
	const odmModel* m_model; // 16, 2
	int m_instanceId; // 24, 6

	// These hold pointers to the final result. The memory
	// associated with these pointers is managed by the
	// display group creator.
	bmeFEMNodeList* displayNode; // 32, 4 Indexed by [nodeIndex]
	bmeFEMElemList* displayElement; // 40, 5
	bmeFEMFaceList* displaySurfFacet; // 48, 6 Indexed by [meshElemIndex][faceIndex]
	bmeFEMEdgeList* displaySurfEdge; // 56, 7 Indexed by [meshElemIndex][faceIndex][edgeIndex]
	bmeFEMNodeList* displaySurfNode; // 64, 8
	omiBlkBitVect* displayDatumOdb; // 72, 9
	omiBlkBitVect* displayDatumUser; // 80, 10
	omiBlkBitVect* displayConstraint; // 88, 11
	bmeFEMElemList* activeElement; // 96, 12 combination of displayElem, surf, edge

	// These are used in the leaves for processing. The
	// memory associated with these pointers is managed
	// by this class.
	bmeFEMNodeList* leafNode; // 104, 13
	bmeFEMElemList* leafElement; // 112, 14
	bmeFEMFaceList* leafSurfFacet; // 120, 15
	bmeFEMEdgeList* leafSurfEdge; // 128, 16
	bmeFEMNodeList* leafSurfNode; // 136, 17
	omiBlkBitVect* leafDatumOdb; // 144, 18
	omiBlkBitVect* leafDatumUser; // 152, 19
	omiBlkBitVect* leafConstraint; // 160, 20

	// Lists for invalid labels gathering.
	cowListString invalidNodeLabelList; // 168, 42
	cowListString invalidNodeSetLabelList; // 200, 50
	cowListString invalidElementLabelList; // 232, 58
	cowListString invalidElementSetLabelList;// 264, 66
	cowListString invalidSurfaceSetLabelList; // 296, 74
	dgtKVarResErrorEnm invalidVarResLeaf; // 360, 90

	bool invalidModelForPick; // 364

	void DetermineActiveNodes();
	void IntegrateLeafState(const dgtKLeafState*);

	// Method for issuing invalid labels warning resulting
	// from expression tree processing. Used by WarnInvalidLeafs
	void WarnInvalidLabels(const QString& groupName);

	// 
	void AddLeafSurfNode(int nodeIndex);

	// Methods to cleanup memory.
	void CleanupLeafNode();
	void CleanupLeafElement();
	void CleanupLeafSurface();
	void CleanupLeafDatum();
	void CleanupLeafConstraint();

	void InitDatumBits(omiBlkBitVect*, omiBlkBitVect*);

	bool m_processCsys; // 365
	bool m_processConstraint; // 365

	bool operator==(const dgtKLeafState& rhs);
	bool operator!=(const dgtKLeafState& rhs);
	dgtKLeafState(const dgtKLeafState& copy);
	dgtKLeafState& operator=(const dgtKLeafState& copy);
};


#endif // #ifndef dgtKLeafState_h