/* -*- mode: c++ -*- */
#ifndef prtFMeshRebuild_h
#define prtFMeshRebuild_h

//
// Includes
//

//
// Begin local includes
//

#include <prtFReMesh.h>
#include <prtFFeature.h>
#include <omuPrimTuple.h>
#include <bmeTypes.h>
#include <vector>
#include <gdyCompositeHitSet.h>
#ifdef _WINDOWS
#include "surfremesh_q4.h"
#endif
//#include "CM2stdafx.h"

using namespace std;
//
// Forward Declaration
//
class bmeMesh;

//
// Base class definition
//

class prtFMeshRebuild : public prtFReMesh
{
public:

    // Constructors, Destructor
	prtFMeshRebuild(
        uint pagenum,
        ftrFeatureList* fl,
        QString region,
        double meshSize,
		QString modelName,
		QString partName);

	prtFMeshRebuild(
		uint pagenum,
		ftrFeatureList* fl,
		gdyCompositeHitSet hit_set,
		double meshSize,
		bool isKeepBoundary,
		QString modelName,
		QString partName);

	prtFMeshRebuild(const prtFMeshRebuild&);
    virtual ~prtFMeshRebuild();
    virtual void Suppress(bool user_supp = true);
    virtual void Resume();
#ifdef _WINDOWS
	static bool RebuildMesh(const vector<str_NODE>& nodesData, const vector<str_ELEMENT>& elementsData, bool keepBoundary, double meshSize, cm2::surfremesh_q4::mesher::data_type& data);
	static bool RebuildMesh(vector<vector<int>>& selectedElemToNodeIDs, vector<vector<array<float, 3>>>& selectedElemNodesPos, const vector<vector<int>>& boundEdge, double meshSize, cm2::surfremesh_q4::mesher::data_type& data);
	bool RebuildMesh2(vector<vector<int>>& selectedElemToNodeIDs, vector<vector<array<float, 3>>>& selectedElemNodesPos, const vector<vector<int>>& boundEdge, vector<int>& newElemLabel);
#endif
	vector<vector<int>> findCommonEdges(const vector<Edge>& group1, const vector<Edge>& group2);

    /////////////////////////////
    // Copy
    //virtual ftrFeature* Copy() const;

    bool Regenerate();
    bool OK() const;       			// is feature sanity OK?

protected:

private:
	enum inputType
	{
		regionType = 1,
		hitSetType = 2
	};

	inputType _inputType;
    bool      _ok;
    QString _region;
	gdyCompositeHitSet _hit_set;
	double _meshSize;
	bool _isKeepBoundary;

public:

    prtFMeshRebuild(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:
    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFMeshRebuild> prtFMeshRebuildAC;

#endif