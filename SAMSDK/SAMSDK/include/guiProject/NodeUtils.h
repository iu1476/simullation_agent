#ifndef _NODEUTILS_H
#define _NODEUTILS_H


#include <cmath>
#include <math.h>
#include <vector>
#include <omuPrimTuple.h>
#include <MeshRefineStrucUtils.h>
#include <cow2DArrayInt.h>

#include <bmeTypes.h>
#include <bmeMesh.h>

using namespace std;



enum elementTypeEnm
{
	elem_Point = 1000,
	elem_Beam,
	elem_Shell,
	elem_Solid,
	elem_All
};

class NodeUtils
{
public:
	NodeUtils();

	~NodeUtils();

	//void newEqualNodesData(int &NodeStartIndex, str_NODE NodesData,
	//	cowListFloat Distance, cowListFloat &coords, int nodesNum, cowListInt &nodesArray);

	//void newUnequalNodesData(int &NodeStartIndex, str_NODE NodesData,
	//	cowListFloat Distance, cowListFloat &coords, int nodesNum, cowListInt &tempNodeArray);

	//void EqualNodesData(int NodeStartIndex, cowListFloat DistanceList, vector<str_NODE> selNodesData,
	//	cowListFloat &coords, int nodesNum, vector<cowListInt> &nodeArray);

	//void EqualNodesData(int NodeStartIndex, cowListDouble DistanceList, vector<str_NODE> selNodesData,
	//	int nodesNum, vector<cowListInt> &nodeArray, vector<str_NODE>& elemNodesData);

	//void EqualNodesData(int NodeStartIndex, cowListDouble DistanceList, vector<str_NODE> selNodesData,
	//	int nodesNum, vector<cowListInt> &nodeArray, vector<str_NODE>& elemNodesData, QVector<int>& nodeLabels);

	//void UnequalNodesData(int NodeStartIndex, vector<str_NODE> selNodesData,
	//	cowListFloat &coords, cowListFloat diatance, int orientationID,
	//	vector<cowListInt> &nodeArray);

	static void getElemsUsingAllNodes(bmeMesh* objectMesh, const cowListInt& nodeIDs, const elementTypeEnm& filterElemType, cowListInt& elementIDs);
	

private:

};



#endif