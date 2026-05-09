/* -*- mode: c++ -*- */
#ifndef prtFDetach_h
#define prtFDetach_h

#include <prtFReMesh.h>
#include <prtFFeature.h>
#include <omuPrimTuple.h>
#include <bmeTypes.h>
#include <vector>
#include <gdyCompositeHitSet.h>
#include <SAMMeshEditTypes.h>

#ifdef _WINDOWS
#include <cm2license.h>
#include <meshtools.h>
#endif
//
// Forward Declaration
//
class bmeMesh;

//
// Base class definition
//

class prtFDetach : public prtFReMesh
{
public:
	
	// Constructors, Destructor
	prtFDetach(
		uint pagenum,
		ftrFeatureList* fl,
		QString modelName,
		QString partName,
		const gdyCompositeHitSet& hit_set);

	prtFDetach(const prtFDetach&);
	virtual ~prtFDetach();
	
	bool Regenerate();
	bool OK() const;       			// is feature sanity OK?

	// get selected edge node ID
	bool getSelectedEdge(cowList<EdgeWithCoordinates>& selectedEdge);
	bool testEdge(cowList<EdgeWithCoordinates>& selectedEdge);

	// get associated element ID
	bool getAssociatedElements(const cowList<EdgeWithCoordinates>& selectedEdge, cowList<str_ELEMENT>& assElems, cowListInt& nodeNeedModify);

	// classify based on element connection relationships
	bool classifyElem(const cowList<EdgeWithCoordinates>& selectedEdge, const cowList<str_ELEMENT>& assElems, cowList<cowList<str_ELEMENT>>& elemClassified);

	// detach elements, the first group of elements remains unchanged
	//bool detachMesh(const cowList<EdgeWithCoordinates>& selectedEdge, cowList<str_NODE>& newNode, cowList<cowList<str_ELEMENT>>& elemClassified);
	bool detachMesh(const cowListInt& nodeNeedModify, cowList<str_NODE>& newNode, cowList<cowList<str_ELEMENT>>& elemClassified);
	bool detachMesh(const cowList<EdgeWithCoordinates>& selectedEdge, const cowListInt& nodeNeedModify, cowList<str_NODE>& newNode, cowList<str_ELEMENT>& allAssoElems);

	// get intersect edge
	bool getIntersectEdge(const cowList<EdgeNode>& edge1, const cowList<EdgeNode>& edge2, cowList<EdgeNode>& interEdge);

protected:

private:

	bool      _ok;
	
	gdyCompositeHitSet _hit_set;

	QString _region;

public:

	virtual typTypeTag     DynTypeId() const;

	static typTypeTag      TypeId();
private:
	clsUid m_ClsUid;
};


typedef ftrAccessor<prtFDetach> prtFDetachAC;

#endif