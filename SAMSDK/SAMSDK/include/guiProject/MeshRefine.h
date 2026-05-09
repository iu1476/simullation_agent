
#ifndef _MESHREFINE_H_
#define _MESHREFINE_H_

//#pragma once

#include "CM2stdafx.h"
#include "MeshRefineUtils.h"
#include <map>

using namespace std;

class FEMData;


class MeshRefine
{
public:
	MeshRefine();
	MeshRefine(FEMData* aFEMData);
	MeshRefine(FEMData* aFEMData1, FEMData* aFEMData2);
	MeshRefine(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData,
		int centerNodeID, int RefinementLevels, string RefinementSizeControl, double RefinementSize);
	MeshRefine(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData,
		int entityType, vector<int> centerEntityID, int RefinementLevels, string RefinementSizeControl, double RefinementSize);
	~MeshRefine();

	int startRefine(bool searchAll = false);
	int startRefineByMould(bool searchAll = false);
	int startRefine2(bool searchAll = false);

#ifdef _WINDOWS
	// get all refine range
	//int allRefineRange(cm2::quadmesh_iso::mesher::data_type& data);
	int allRefineRange(cm2::surfremesh_q4::mesher::data_type& data, bool searchAll = false);

	// refine the center
	int refineCenter(cm2::surfremesh_q4::mesher::data_type& data);

	int refineOneElement(const int& elementIDs, int numSplit, double tol, cm2::surfremesh_q4::mesher::data_type& data);
	int refineCenterElements(const vector<int>& elementIDs, double refineSize, double tol, cm2::surfremesh_q4::mesher::data_type& tempData);
	int refineCenterElements(const vector<int>& elementIDs, int numSplit, double tol, cm2::surfremesh_q4::mesher::data_type& data);
	int refineSecondCircleElements(cm2::surfremesh_q4::mesher::data_type& data, const vector<int>& elementIDs, double tol);
	int refineThirdCircleElements(cm2::surfremesh_q4::mesher::data_type& data, const vector<int>& elementIDs, double tol);

	bool divisionByMould(int elemID, vector<vector<int>> nodesInEachEdges, cm2::surfremesh_q4::mesher::data_type& data, double tol, bool thridCicle = false, bool useQuadFirst = true, EdgeNode changeEdge = EdgeNode());
	bool divisionByMould(str_ELEMENT aElem, vector<vector<int>> nodesInEachEdges, cm2::surfremesh_q4::mesher::data_type& data, double tol, bool thridCicle = false, bool useQuadFirst = true, EdgeNode changeEdge = EdgeNode());
	bool divisionConnerElements(int elemID, vector<vector<int>> nodesInEachEdges, cm2::surfremesh_q4::mesher::data_type& data, double tol);

	bool splitElemUsingHardNode(int elemID, vector<vector<int>> nodesInEachEdges, cm2::surfremesh_q4::mesher::data_type& data, double tol, bool useHardEdge = true);
	bool splitElemUsingHardNode(str_ELEMENT aElem, vector<vector<int>> nodesInEachEdges, cm2::surfremesh_q4::mesher::data_type& data, double tol, bool useHardEdge = true);
#endif
	//void calcNumLayers(int numSplitedEdges, int& numLayers, vector<int>& numEdgesOfLayer, bool firstLayer = true);
	void calcNumLayersQuadFirst(int numSplitedEdges, vector<int>& numEdgesOfLayer, vector<vector<int>>& numSegForElemEachLayer, bool thridCicle, bool firstLayer = true);
	void calcNumLayersQuadFirst(int numSplitedEdges, vector<int>& numEdgesOfLayer, vector<vector<int>>& numSegForElemEachLayer, int targetLayer = 3, bool firstLayer = true);
	void calcNumLayersTriFirst(int numSplitedEdges, vector<int>& numEdgesOfLayer, vector<vector<int>>& numSegForElemEachLayer, bool thridCicle, bool firstLayer = true);

	// in order to unify the number layer of elements, calc the priority and division type of each element
	// if priorityDivision = 0 for not division
	// if priorityDivision = 1 for use quad and division at first
	// if priorityDivision = 2 for use tri and division at first
	// if priorityDivision = 3 for use quad and division at last
	// if priorityDivision = 4 for use tri and division at last
#ifdef _WINDOWS
	void unifyElemLayer(cm2::surfremesh_q4::mesher::data_type& data, const vector<int>& elementIDs, const vector<int>& elementsStatus, double tol, vector<int>& priorityDivision);
#endif
	enum twoSegSpliteType
	{
		Direction = 1,
		addLeft = 2,
		addRight = 3
	};
#ifdef _WINDOWS
	void createOneSegElem(const str_NODE (&divisionElemNode)[4], cm2::surfremesh_q4::mesher::data_type & data, double tol);
	void createTwoSegElem(const str_NODE(&divisionElemNode)[4], const str_NODE& insideNode, cm2::surfremesh_q4::mesher::data_type & data, double tol, twoSegSpliteType type);
	void createThreeSegElem(const str_NODE(&divisionElemNode)[4], const str_NODE(&insideNode)[2], cm2::surfremesh_q4::mesher::data_type & data, double tol);
	void createFourSegElem(const str_NODE(&divisionElemNode)[4], const str_NODE(&insideNode)[3], cm2::surfremesh_q4::mesher::data_type & data, double tol);
	void createFiveSegElem(const str_NODE(&divisionElemNode)[4], const str_NODE(&insideNode)[4], cm2::surfremesh_q4::mesher::data_type & data, double tol);

	void addNewElement(cm2::surfremesh_q4::mesher::data_type& data, const str_ELEMENT& aElement, double tol);
#endif
	void setMeshSize(double min_h, double max_h);
	void setCenterPos(double[3]);
	void setRefineRange(double[3]);
	void setAllRange(double[3]);
	int setFEMDate(FEMData* aFEMData);
#ifdef _WINDOWS
	//void renumberAndHardNode(cm2::surfremesh_q4::mesher::data_type& data, vector<Node>& hardNodes = vector<Node>(), vector<EdgeNode>& hardEdges = vector<EdgeNode>());
	void removeMeshData(cm2::surfremesh_q4::mesher::data_type& data1, cm2::surfremesh_q4::mesher::data_type& data2);
	//void addMeshDataAndRenumber(cm2::surfremesh_q4::mesher::data_type& data1, cm2::surfremesh_q4::mesher::data_type& data2, const vector<int>& usefulNodeID = vector<int>());
#endif
	FEMData* getRefineMeshData();
	void NastranBDFOutput(string fileName = "");

public:
	void getAverageElemSize(const vector<int>& ElementsList, double& elemSize);
	void getElementNodes(const vector<int>& ElementsList, vector<int>& elemNodes);
	int getPublicNodes(const vector<int>& oneEdgeList, const vector<int>& NodeList);
#ifdef _WINDOWS
	void transModelToCM2(const vector<int>& ElementsList, cm2::surfremesh_q4::mesher::data_type& data, bool tran2trim = true, bool elemRenumber = false, vector<int>& usefulNodeID = vector<int>());
#endif
	void getAllRefineElements(vector<int>& allRefineElements, vector<int>& allRefineElementNodes);
#ifdef _WINDOWS
	void refineBarElements(const vector<int>& ElementsList, cm2::surfremesh_q4::mesher::data_type& data, double tol = 1.e-3);
#endif
	double getTol() { return _tol; }

private:

	double _min_h, _max_h;
	double centerPos[3];
	double refineRange[3];
	double allRange[3];
	FEMData* inputData;

private:
	vector<str_NODE> _allNodesData;
	vector<str_ELEMENT> _allElementsData;
	int _centerNodeID;
	int _RefinementLevels;
	string _RefinementSizeControl;
	double _RefinementSize;
	double _tol;

	int _nodeOffset;
	int _numSplit;
	
	map<int, int> nodeMap;	//node id to index
	map<int, int> elemMap;	//element id to index
	map<int, vector<int>> _nodeAssElem;	//node id associate to elements

	vector<int> _allRefineElements;
	vector<int> _allRefineElementNodes;

	// only for split by mould
	vector<int> _entityIDs;
	int _entityType;	// 0 for node, 1 for element

private:
	FEMData* resultData;
};




#endif