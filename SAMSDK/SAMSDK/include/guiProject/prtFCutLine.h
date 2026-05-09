/* -*- mode: c++ -*- */
#ifndef prtFCutLine_h
#define prtFCutLine_h

#include <prtFReMesh.h>
#include <prtFFeature.h>
#include <omuPrimTuple.h>
#include <bmeTypes.h>
#include <vector>
#include <gdyCompositeHitSet.h>
#include <g3dPoint.h>

#ifdef _WINDOWS
#include "surfremesh_q4.h"
#endif

//
// Forward Declaration
//
class bmeMesh;

//
// Base class definition
//

class prtFCutLine : public prtFReMesh
{
public:
	
	// Constructors, Destructor
	prtFCutLine(
		uint pagenum,
		ftrFeatureList* fl,
		QString modelName,
		QString partName,
		g3dPoint startPoint,
		g3dPoint endPoint);

	prtFCutLine(const prtFCutLine&);
	virtual ~prtFCutLine();
	
	bool Regenerate();
	bool OK() const;       			// is feature sanity OK?

	bool getAssEntities(vector<int>& assElemIDs, vector<str_ELEMENT>& allAssElements, vector<str_NODE>& allNodes);
#ifdef _WINDOWS
	bool cutLineWithMeshRebuild(const vector<str_ELEMENT> allAssElems, const vector<str_NODE> allAssNodes, g3dPoint startPoint, g3dPoint endPoint, cm2::surfremesh_q4::mesher::data_type& data);
	bool calcInterPoint(cm2::surfremesh_q4::mesher::data_type& data, g3dPoint startPoint, g3dPoint endPoint, vector<Node>& hardNodes, double tol = 1.0e-6);
	bool splitBeamElems(cm2::DoubleMat& pos, cm2::UIntMat& connectB, const vector<Node>& hardNodes, double tol = 1.0e-6);
#endif
protected:

	g3dPoint _startPoint, _endPoint;

private:

	bool      _ok;
	
	//QString _region;

public:

	//virtual typTypeTag     DynTypeId() const;
	//static typTypeTag      TypeId();
private:
	clsUid m_ClsUid;
};


typedef ftrAccessor<prtFCutLine> prtFCutLineAC;

#endif