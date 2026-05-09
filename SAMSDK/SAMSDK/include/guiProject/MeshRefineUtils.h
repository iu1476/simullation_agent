
#ifndef _MESHREFINEUTILS_H_
#define _MESHREFINEUTILS_H_

#pragma once

#include "CM2stdafx.h"
#include "MeshRefineStrucUtils.h"
#include "MeshUtils.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <unordered_map>

using namespace std;

#ifndef PI
#define  PI             ( 3.141592653589793238462643383279 )
#endif


void SortBoundaryEdge(const vector<EdgeNode>& freeEdges, vector<vector<EdgeNode>>& allBoundarys);



template <class RemeshData>
void GetFreeEdge(RemeshData& data, vector<EdgeNode>& freeEdges, vector<Node>& freeNodes, vector<vector<EdgeNode>>& allBoundarys, vector<EdgeNode>& allEdge = vector<EdgeNode>())
{
	freeEdges.clear();
	freeNodes.clear();
	allBoundarys.clear();

	// get free edge and hard nodes
	//vector<EdgeNode> allEdge;
	vector<int>	countEdge;
	allEdge.clear();
	countEdge.clear();

	int row = data.connectM.rows();
	if (row <= 2) return;

	// count the edge used
	for (int i = 0; i < data.connectM.cols(); i++)
	{
		int tempIndex = data.connectM(2, i);
		if (tempIndex < 0)
			continue;

		for (int j = 0; j < data.connectM.rows(); j++)
		{
			int index1, index2;
			index1 = data.connectM(j, i);
			if (j == data.connectM.rows() - 1)
				index2 = data.connectM(0, i);
			else
				index2 = data.connectM(j + 1, i);

			if (index2 < 0)
				break;

			EdgeNode tempEdgeNode;
			tempEdgeNode.startNodeID = index1;
			tempEdgeNode.endNodeID = index2;
			tempEdgeNode.edgeLength = sqrt(pow(data.pos(0, index1) - data.pos(0, index2), 2) + pow(data.pos(1, index1) - data.pos(1, index2), 2) + pow(data.pos(2, index1) - data.pos(2, index2), 2));

			int indexEdge = -1;
			for (int k = 0; k < allEdge.size(); k++)
			{
				if (allEdge[k] == tempEdgeNode)
				{
					indexEdge = k;
					countEdge[indexEdge] ++;
					break;
				}
			}
			if (indexEdge == -1)
			{
				allEdge.push_back(tempEdgeNode);
				countEdge.push_back(1);
			}
		}
	}

	// get free edge and node
	for (int i = 0; i < allEdge.size(); i++)
	{
		if (countEdge[i] == 1)
		{
			freeEdges.push_back(allEdge[i]);

			Node tempNode;
			tempNode.NodeID = allEdge[i].startNodeID;
			tempNode.NodeXYZ[0] = data.pos(0, allEdge[i].startNodeID);
			tempNode.NodeXYZ[1] = data.pos(1, allEdge[i].startNodeID);
			tempNode.NodeXYZ[2] = data.pos(2, allEdge[i].startNodeID);
			freeNodes.push_back(tempNode);

			tempNode.NodeID = allEdge[i].endNodeID;
			tempNode.NodeXYZ[0] = data.pos(0, allEdge[i].endNodeID);
			tempNode.NodeXYZ[1] = data.pos(1, allEdge[i].endNodeID);
			tempNode.NodeXYZ[2] = data.pos(2, allEdge[i].endNodeID);
			freeNodes.push_back(tempNode);
		}

	}

	// unique
	sort(freeNodes.begin(), freeNodes.end());
	freeNodes.erase(unique(freeNodes.begin(), freeNodes.end()), freeNodes.end());

	// get boundary and holes
	SortBoundaryEdge(freeEdges, allBoundarys);

}

void GetFreeEdge(const vector<str_ELEMENT>& allElem, vector<EdgeNode>& freeEdges, vector<vector<EdgeNode>>& allBoundarys);

#ifdef _WINDOWS
// split mesh by embed nodes
void splitWithHardNode(cm2::surfremesh_q4::mesher::data_type& data, vector<Node>& hardNodes, double tol = 1e-6);

// split mesh by embed nodes, using octree
void splitWithHardNode2(cm2::surfremesh_q4::mesher::data_type& data, vector<Node>& hardNodes, double tol = 1e-6);

// split mesh by embed nodes, using function find_in_box
void splitWithHardNode3(cm2::surfremesh_q4::mesher::data_type& data, vector<Node>& hardNodes, double tol = 1e-6);

void renumberAndHardNode(cm2::surfremesh_q4::mesher::data_type& data, vector<Node>& hardNodes = vector<Node>(), vector<EdgeNode>& hardEdges = vector<EdgeNode>());

void mergeNodeWithHardNode(cm2::surfremesh_q4::mesher::data_type& data, vector<Node>& hardNodes = vector<Node>(), vector<EdgeNode>& hardEdges = vector<EdgeNode>(), double tol = 1e-6);
#endif
//  calculate area of  calculate;
void CalcTriArea(double[], double[], double[], double&);


int GetNodeIndex(vector<Node>& freeNodes, int NodeID );

#ifdef _WINDOWS
bool splitAndCreateNewPoint(cm2::surfremesh_q4::mesher::data_type& data, EdgeNode& oneEdge, int numSplit, vector<Node>& hardNodes = vector<Node>(), vector<EdgeNode>& hardEdges = vector<EdgeNode>(), int nodeOffset = -1);
bool splitAndCreateNewPoint(cm2::surfremesh_q4::mesher::data_type& data, vector<int>& usefulNodeID, EdgeNode& oneEdge, int numSplit, vector<Node>& hardNodes = vector<Node>(), vector<EdgeNode>& hardEdges = vector<EdgeNode>(), int nodeOffset = -1);
bool splitAndCreateNewPoint(cm2::surfremesh_q4::mesher::data_type& data, Octree* aOctree, EdgeNode& oneEdge, int numSplit, vector<Node>& hardNodes, vector<EdgeNode>& hardEdges, int nodeOffset);
bool splitAndCreateNewPoint(cm2::surfremesh_q4::mesher::data_type& data, const cm2::meshtools::node_detector& nodeDector, EdgeNode& oneEdge, int numSplit, vector<Node>& hardNodes = vector<Node>(), vector<EdgeNode>& hardEdges = vector<EdgeNode>(), int nodeOffset = -1);

int getRefineMeshData(DoubleMat& pos, UIntMat& connectM, vector<int>& allRefineElements = vector<int>(), vector<int>& allRefineElementNodes = vector<int>());
#endif
double getTol();

//int getHatchCornerData(DoubleMat& pos, UIntMat& connectM, vector<int>& allRefineElements = vector<int>());
string TransToString(double d, int Num = 8);
#ifdef _WINDOWS
void createRefineBDF(DoubleMat pos, UIntMat connectM, string filename = "", UIntMat hardEdge = UIntMat());
#endif
void createRefineBDF(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData, string filename = "");

#ifdef _WINDOWS
template <class RemeshData>
void translateToCM2(const vector<str_NODE>& nodesData, const vector<str_ELEMENT>& elementsData, RemeshData& data)
{
	data.clear();
	if (nodesData.size() <= 0 || elementsData.size() <= 0)
		return;

	vector<str_NODE> allNodesData;
	vector<str_ELEMENT> allElementsData;
	allNodesData = nodesData;
	allElementsData = elementsData;

	// unique
	sort(allNodesData.begin(), allNodesData.end());
	allNodesData.erase(unique(allNodesData.begin(), allNodesData.end()), allNodesData.end());

	sort(allElementsData.begin(), allElementsData.end());
	allElementsData.erase(unique(allElementsData.begin(), allElementsData.end()), allElementsData.end());

	DoubleMat pos;
	UIntMat connectM;
	pos.clear();
	connectM.clear();

	pos.resize(3, allNodesData.back().NodeID + 1, 0.);
	for (int i = 0; i < allNodesData.size(); i++)
	{
		pos(0, allNodesData[i].NodeID) = allNodesData[i].Node_xyz[0];
		pos(1, allNodesData[i].NodeID) = allNodesData[i].Node_xyz[1];
		pos(2, allNodesData[i].NodeID) = allNodesData[i].Node_xyz[2];
	}

	connectM.resize(4, allElementsData.size(), -1);
	for (int i = 0; i < allElementsData.size(); i++)
	{
		for (int k = 0; k < allElementsData[i].NodeID.size(); k++)
		{
			int nodeIndex = allElementsData[i].NodeID[k];
			connectM(k, i) = nodeIndex;
		}
	}

	data.pos = pos;
	data.connectM = connectM;

}

void CM2ToModel(const cm2::surfremesh_q4::mesher::data_type& data, vector<str_NODE>& nodesData, vector<str_ELEMENT>& elementsData);

void NastranInput(char* filename, DoubleMat& pos, UIntMat& connect0, UIntMat& connect1, vector<EdgeNode>& beamElement);
#endif
void NastranInput(char* filename, vector<str_NODE>& allNodesData, vector<str_ELEMENT>& allElementsData);

double calcTwoNodeLength(const str_NODE node1, const str_NODE node);

bool areVectorsSameDirection(const double vector1[3], const double vector2[3], double tolerance = 1e-3);
bool areVectorsCollinear(const double vector1[3], const double vector2[3], double tolerance = 0.5);
bool isPointOnSegment(const double point[3], const double segmentStart[3], const double segmentEnd[3], double tolerance = 1.e-3);
bool isPointOnSegment(const str_NODE node1, const str_NODE nodeStart, const str_NODE nodeEnd, double tolerance = 1.e-3);
bool segmentsOverlapAndContained(const double A[3], const double B[3], const double C[3], const double D[3], bool& sameDir, double tol = 1.e-3);

vector<int> findCommonValues(const vector<int>& vec1, const vector<int>& vec2);
vector<int> findCommonValues(const unordered_map<int, int>& freq_Map, const vector<int>& vec2);

#ifdef _WINDOWS
void addMeshDataAndRenumber(cm2::surfremesh_q4::mesher::data_type& data1, cm2::surfremesh_q4::mesher::data_type& data2, const vector<int>& usefulNodeID = vector<int>());
void addNodeData(cm2::surfremesh_q4::mesher::data_type& data1, vector<str_NODE>& nodesData);
#endif
//bool vectorCrossProduct(const double vector1[3], const double vector2[3], double(&vector3)[3], bool normal = true);
template <typename T>
bool vectorCrossProduct(const T vector1[3], const T vector2[3], T(&vector3)[3], bool normal = true)
{
	vector3[0] = vector2[1] * vector1[2] - vector2[2] * vector1[1];
	vector3[1] = vector2[2] * vector1[0] - vector2[0] * vector1[2];
	vector3[2] = vector2[0] * vector1[1] - vector2[1] * vector1[0];

	double length = sqrt(pow(vector3[0], 2) + pow(vector3[1], 2) + pow(vector3[2], 2));
	if (length <= 0)
		return false;

	if (normal)
	{
		vector3[0] = vector3[0] / length;
		vector3[1] = vector3[1] / length;
		vector3[2] = vector3[2] / length;
	}

	return true;
}

// calculate two vector angle cos 
template <typename T>
bool twoVectorCos(const T vector1[3], const T vector2[3], T& cosr, T tol = 1.E-3)
{
	cosr = -2.;
	T lengthVec1, lengthVec2;
	lengthVec1 = sqrt(pow(vector1[0], 2) + pow(vector1[1], 2) + pow(vector1[2], 2));
	lengthVec2 = sqrt(pow(vector2[0], 2) + pow(vector2[1], 2) + pow(vector2[2], 2));
	if (lengthVec1 <= tol || lengthVec2 <= tol)
		return false;

	cosr = (vector1[0] * vector2[0] + vector1[1] * vector2[1] + vector1[2] * vector2[2]) / (lengthVec1 * lengthVec2);

	if (cosr > 1.)
		cosr = 1.0;

	if (cosr < -1.)
		cosr = -1.0;

	return true;
}



// calculate two vector angle, 0~180
template <typename T>
bool twoVectorAngle(const T vector1[3], const T vector2[3], T& angle)
{
	T cosr;
	if (!twoVectorCos(vector1, vector2, cosr))
		return false;

	angle = acos(cosr) * 180 / PI;

	if (!isinf(angle) && !isnan(angle))
		return true;
	else
		return false;
}


// calculate two vector angle, 0~90
template <typename T>
bool twoVectorIncludedAngle(const T vector1[3], const T vector2[3], T& angle)
{
	T cosr;
	if (!twoVectorCos(vector1, vector2, cosr))
		return false;

	angle = acos(abs(cosr)) * 180 / PI;

	if (!isinf(angle) && !isnan(angle))
		return true;
	else
		return false;

	
}

// calculate the normal of three point
template <typename T>
bool threePointNormal(const T point1[3], const T point2[3], const T point3[3], T(&normalVector)[3])
{
	T vector1[3], vector2[3];
	for (int i = 0; i < 3; i++)
	{
		vector1[i] = point2[i] - point1[i];
		vector2[i] = point3[i] - point1[i];
	}

	return vectorCrossProduct(vector1, vector2, normalVector);
}

#endif
