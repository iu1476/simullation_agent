/* -*- mode: c++ -*- */
#ifndef prtFReMesh_h
#define prtFReMesh_h

//
// Includes
//

//
// Begin local includes
//
#include <gdyCompositeHitSet.h>
#include <prtFFeature.h>
#include <omuPrimTuple.h>

#include <bmeTypes.h>
#include <bmeMesh.h>
#include <vector>

#include <MeshRefineStrucUtils.h>
#include <SAMMeshEditTypes.h>
#ifdef _WINDOWS
#include <cm2license.h>
#include <meshtools.h>
#endif
//
// Forward Declaration
//
class bmeMesh;
class GEOPoint;

using namespace std;

//
// Base class definition
//

// modify by xym on 20240409, not inheriting from the prtFFeature class
//class prtFReMesh : public prtFFeature
class prtFReMesh
{
public:

    // Constructors, Destructor
	prtFReMesh(uint pagenum, ftrFeatureList* fl, QString modelName = "", QString partName = "");
	prtFReMesh(const prtFReMesh&);

    virtual ~prtFReMesh();
    virtual void Suppress(bool user_supp = true);
    virtual void Resume();

	void GetSelectedSet(gdyCompositeHitSet, cowListInt&);
	void GetSelectedElements(gdyCompositeHitSet, bmeElementData&, cowListInt&, vector<cowListInt>&);
	void GetBeamOfElement(gdyCompositeHitSet hit_set, bmeElementData& elementData, cowListInt& BeamIds);
	void GetSelectedEdge(gdyCompositeHitSet, bmeElementData&, vector<cowListInt>&, cowListInt&);
	void GetSelectedEdge(gdyCompositeHitSet, bmeElementData&, vector<EdgeNode>&);
	void GetFilletSelect(gdyCompositeHitSet, bmeElementData&, cowListInt&, cowListInt&, cowListInt&, vector<BeamNode>&);
	void GetAllNodesData(bmeNodeData&, vector<str_NODE>&);
	void GetAllNodesID(bmeNodeData&, vector<int>&);
	void GetAllElementsData(bmeElementData&, vector<str_ELEMENT>&);
	str_NODE GetNodeIDAndCoordinates(bmeNodeData&, int);
	void getNodeIDAndCoordinates(bmeNodeData& nodeData, int id, GEOPoint& point);
	str_NODE GetNodeIDAndCoordinatesForBeamToPlate(bmeNodeData& nodeData, g3dVector Offset, int id);
	void addNewNodes(bmeNodeData&, vector<str_NODE>, int&);
	void addNewNodes(bmeNodeData&, int, vector<vector<str_NODE>>, int&);
	//bool deleteOldElement(ftrFeatureList* fl, const vector<int>& interElemIDs);
	//bool createNewElement(ftrFeatureList* fl, const cm2::DoubleMat& pos, const cm2::UIntMat& connectM, vector<int>& newElemLabel, vector<int>& newElemNodes = vector<int>());
	//bool updateSet(ftrFeatureList* fl, const vector<int>& oldElemIDs, const vector<int>& newElemLabel, vector<int>& originalNodeID = vector<int>(), vector<int>& newNodeID = vector<int>());
	//bool mergeNodes(ftrFeatureList* fl, QString modelRange = "entire", const vector<int>& originalNodeID = vector<int>(), const vector<int>& newNodeID = vector<int>());

	void addNewQuadElements(int, vector<cowListInt>, cowListInt&, cowListInt&, vector<int>&, int&);
	bool isParallelToPlane(Vector3D& v1, Vector3D& v2);
	bool deleteOldElement(const vector<int>& interElemIDs);
#ifdef _WINDOWS
	bool createNewElement(const cm2::DoubleMat& pos, const cm2::UIntMat& connectM, vector<int>& newElemLabel, vector<int>& newElemNodes = vector<int>());
	bool createNewElement2(const cm2::DoubleMat& pos, const cm2::UIntMat& connectM, vector<int>& newElemLabel, vector<int>& newElemNodes = vector<int>());
#endif
	bool createNewNodes(const cowList<str_NODE>& newNodes);
	bool modifyElemConnection(const cowList<str_ELEMENT>& modifiedElems);

	// get free edge
	bool getFreeEdge(const cowList<str_ELEMENT>& selectedElems, cowList<EdgeNode>& freeEdge);
	static bool getFreeEdge(const vector<str_ELEMENT>& selectedElems, vector<EdgeNode>& freeEdge);

	// get free edge
	bool getAllFreeEdgeAndNode(cowList<EdgeNode>& freeEdge, cowListInt& freeEdgeNodes);

	// modify by xym on 20240530, Improve efficiency by using octree
	bool updateSet(const vector<int>& oldElemIDs, const vector<int>& newElemLabel, bool deleteOldElem = true, bool mergeNodes = true);
	bool updateSet2(const vector<int>& oldElemIDs, const vector<int>& newElemLabel, vector<int>& originalNodeID, vector<int>& newNodeID);
	bool updateSet3(const cowListInt& oldElemIDs, const vector<int>& newElemLabel, vector<int>& originalNodeID, vector<int>& newNodeID);

	bool mergeNodes(QString modelRange = "entire", const vector<int>& originalNodeID = vector<int>(), const vector<int>& newNodeID = vector<int>(), double tol = 0.005);
	bool mergeNodes(QString modelRange, const cowListInt& originalNodeID, const vector<int>& newNodeID = vector<int>(), double tol = 0.005);

protected:

    bmeMesh*  _mesh;
	ftrFeatureList* _fl;
	int _InstanceId;

	QString _modelName;
	QString _partName;

public:

    prtFReMesh(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:
    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFReMesh> prtFReMeshAC;

#endif