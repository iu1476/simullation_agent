/* -*- mode: c++ -*- */
#ifndef dgtKDisplayGroupInstance_h
#define dgtKDisplayGroupInstance_h

//
// Begin Local includes
//
#include <dgtKLeafState.h>

#include <dgbKDisplayGroupInstance.h>
#include <cowListInt.h>

#include <odpCOdbPlotOptionsCTX.h>

#include <omiBlkBitVect.h>
#include <cowListString.h>
#include <bmeFEMElemList.h>
#include <bmeFEMNodeList.h>

//
// SECTION: Forward declarations
//
class visKDisplayGroupInstanceCat;
class dgbKDisplayGroup;
struct gdrDLId;
class odmModel;

//
// SECTION: Class definition
//

class dgtKDisplayGroupInstance : public dgbKDisplayGroupInstance
{
	friend class visKDisplayGroupInstanceCat;

public:
	virtual ~dgtKDisplayGroupInstance();

	// The user of this class should use the following methods
	// to determine the usefullness of this display group.
	// The implementation will detect whether there are any
	// displayable nodes and elements in the group. If there are
	// none, then it will not notify the clients. It is up to
	// them to check the display group and do the appropriate
	// thing to prevent processing of the model. This is done
	// to avoid useless cycles computing an empty face/edge list
	// and/or field data.
	bool HasDisplayElement() const { return hasDisplayElement; }
	bool HasDisplaySurface() const { return hasDisplaySurface; }
	bool HasDisplayNode() const { return hasDisplayNode; }
	bool HasDisplayDatum() const { return hasDisplayDatum; }
	bool HasDisplayConstraint() const { return hasDisplayConstraint; }

	void AddAssocElements();

	// Used to track whether the display part instances/classes has changed since the
	// last time this object was updated. If the return value is
	// true, then any model data that is processed on the part instance, class 
	// level needs to be regenerated to ensure that it is complete
	// for the new display group.
	bool ChangedDisplayInsts() const { return changedDisplayInsts; }
	bool ChangedDisplayClasses() const { return changedDisplayClasses; }

	// Verifyx that arguments are same as current. Used to
	// determine whether this object can be used by another
	// viewport.
	virtual bool Verify(dgbKDisplayGroup* displayGroup) const;

	// Used to track whether user specified type of item
	bool SpecifiedNode() const { return specifiedNode; }
	bool SpecifiedElement() const { return specifiedElement; }
	bool SpecifiedSurface() const { return specifiedSurface; }

	omuPrimitive* Nodes() const;
	omuPrimitive* Elements() const;

	bool ActiveNode(int piId, int ndIdx) const
	{
		return activeNode[piId] && activeNode[piId]->GetBit(ndIdx);
	}

	const bmeFEMNodeList* ActiveNodes(int piId) const
	{
		return activeNode[piId];
	}

	////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////
	//
	// The following methods *require* that the current part instance be set.
	//
	////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////
	bool DisplayInst(int instId) const;
	const omiBlkBitVect& DisplayInst() const;

	///////////
	bool DisplayElement(int instId,
		int elemIndex) const;
	const bmeFEMElemList* DisplayInstElement(int instId) const;

	bool DisplayClass(int instId, int classIndex) const;
	const omiBlkBitVect& DisplayClass(int instId) const;

	const bmeFEMElemList* ActiveInstElement(int instId) const;


	///////////
	bool DisplayNode(int instId, int instNodeIndex) const;
	const bmeFEMNodeList* DisplayInstNode(int instId) const;

	///////////
	const bmeFEMFaceList* DisplaySurfFacet(int instId) const;
	const bmeFEMEdgeList* DisplaySurfEdge(int instId) const;
	const bmeFEMNodeList* DisplaySurfNode(int instId) const;

	const omiBlkBitVect* DisplayDatumCsysOdb(int instId) const;
	const omiBlkBitVect* DisplayDatumCsysUser(int instId) const;

	void DisplayDatumCsysOdb(int instId, omiBlkBitVect&) const;
	void DisplayDatumCsysUser(int instId, omiBlkBitVect&) const;

	// Bounding box calculation and access
	void ComputeBoundingBox();

	bool IsObsolete() const { return isObsolete; }
	void UpdateObserver();
	double TimeStamp() const { return timeStamp; }

	// plot options associated with the dg
	const odpCOdbPlotOptionsCTX& ConstOdbPlotOptionsCTX() const
	{
		return odbPlotOptionsCTX;
	}

	void SetOdbPlotOptionsCTX(const odpCOdbPlotOptionsCTX& ctx)
	{
		odbPlotOptionsCTX = ctx;
	}

protected:
	const odmModel* m_model; // 88, 11
	int m_numInstances; // 96, 24
	odpCOdbPlotOptionsCTX odbPlotOptionsCTX; // 104

	// keeps track of datum sect instance id
	int datumSectId; // 1784, 446
	int assyInstId; // 1788, 447

	// Used to track empty display group.
	// True if at least one part instance has elements or nodes active
	// False if no elements or nodes are active.
	bool hasDisplayElement; // 1792
	bool hasDisplaySurface; // 1793
	bool hasDisplayNode; // 1794
	bool hasDisplayDatum; // 1795
	bool hasDisplayConstraint; // 1796

	// Used to track a change in the part instances and element classes to be displayed.
	bool changedDisplayInsts; // 1797
	bool changedDisplayClasses; // 1798

	// Used to track setting of "active" lists
	bool specifiedNode; // 1799
	bool specifiedElement; // 1800
	bool specifiedSurface; // 1801

	void AllocMemory();
	void CleanUpMemory();

	/////////////////////////////////////////////////////////////////
	//
	// Client methods
	//
	// Inherited method from dgbKDisplayGroupObserver. Called by dgbKDisplayGroup
	// to indicate the display group has changed.
	virtual void UpdateObserverProcessAll();
	virtual void UpdateObserverProcessTop();

	void SetRgnClsNodeBits(const odiKMesh& mesh,
		dgtKLeafState* currentLeaf,
		bool isAssyInst,
		expActionEnm action = exp_ACTION_NONE);

	const odmModel& ConstModel() const;

	/////////////////////////////////////////////////////////////////
	//
	// Method to force update of display group.

	bool isObsolete; // 1802

	double timeStamp; // 1808, 226

	virtual bool UpdateDisplay(bool skipWarnings = false);
	void RemoveNonActiveClasses();

	// List of elements, surfaces and nodes to be displayed.
	dgtKLeafState** displayLeafState;  // 1816, 227

	// If part instance is to be displayed
	omiBlkBitVect displayInst; // 1824

	// List of element classes to be displayed.
	omiBlkBitVect** displayClass; // 1872, 234

	// List of nodes active in model. Computed as the union of
	// the display nodes (i.e. those nodes the user specifically
	// asked to see) and the active element nodes (i.e. those nodes
	// in the elements the user specifically asked to see). This
	// list is used whenever pure nodal data is to be processed
	// (i.e. deformed coordinates).
	bmeFEMNodeList** activeNode; // 1880, 235

	// can only be created from dgInstCat
	dgtKDisplayGroupInstance(int id,
		dgbKDisplayGroup* displayGroup,
		const odmModel* model,
		float featureAngle,
		dgbKDisplayGroupInstanceCat* dgInstCat);

private:
	// secret
	dgtKDisplayGroupInstance(const dgtKDisplayGroupInstance&);

};

//
// SECTION: Inlines
//


inline const omiBlkBitVect&
dgtKDisplayGroupInstance::DisplayInst() const
{
	return displayInst;
}

//////////

inline bool
dgtKDisplayGroupInstance::DisplayClass(
	int instId,
	int classIndex
) const
{
	return (*displayClass[instId])[classIndex];
}

inline const omiBlkBitVect&
dgtKDisplayGroupInstance::DisplayClass(
	int instId
) const
{
	return *displayClass[instId];
}

//////////

inline bool
dgtKDisplayGroupInstance::DisplayElement(
	int instId,
	int elemIndex
) const
{
	return displayLeafState[instId]->DisplayElement()->GetBit(elemIndex);
}

inline const bmeFEMElemList*
dgtKDisplayGroupInstance::DisplayInstElement(
	int instId
) const
{
	return displayLeafState[instId]->DisplayElement();
}

inline const bmeFEMElemList*
dgtKDisplayGroupInstance::ActiveInstElement(
	int instId
) const
{
	return displayLeafState[instId]->ActiveElement();
}

//////////

inline bool
dgtKDisplayGroupInstance::DisplayNode(
	int instId,
	int instNodeIndex
) const
{
	return displayLeafState[instId]->DisplayNode()->GetBit(instNodeIndex);
}

inline const bmeFEMNodeList*
dgtKDisplayGroupInstance::DisplayInstNode(
	int instId
) const
{
	return displayLeafState[instId]->DisplayNode();
}

//////////

inline const bmeFEMFaceList*
dgtKDisplayGroupInstance::DisplaySurfFacet(int instId) const
{
	return displayLeafState[instId]->DisplaySurfFacet();
}

inline const bmeFEMEdgeList*
dgtKDisplayGroupInstance::DisplaySurfEdge(int instId) const
{
	return displayLeafState[instId]->DisplaySurfEdge();
}

inline const bmeFEMNodeList*
dgtKDisplayGroupInstance::DisplaySurfNode(int instId) const
{
	return displayLeafState[instId]->DisplaySurfNode();
}

#endif // #ifndef dgtKDisplayGroupInstance_h