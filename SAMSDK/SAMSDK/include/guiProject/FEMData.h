
#ifndef _FEMDATA_H_
#define _FEMDATA_H_

#pragma once

#include "CM2stdafx.h"
#include "RefineExport.h"
#include "MeshRefineUtils.h"

#include <vector>
#include <map>
#include <array>

using namespace std;
#ifdef _WINDOWS
using namespace cm2;
#endif

class REFINEMESH_API FEMData
{
public:
	FEMData();
	FEMData(string filename);
	FEMData(string filename, double center[3], double refineRange[3], double allRange[3]);

	FEMData(vector<str_NODE>& allNodesData, vector<str_ELEMENT>& allElementsData, bool tran2trim = true);
#ifdef _WINDOWS
	FEMData(const DoubleMat& pos0, const UIntMat& connectM0);
#endif
	FEMData(vector<int> interNodeIDs, vector<array<float, 3>> InterNodesLocation, vector<int> interElemLabels, vector<vector<int>> InterElemToNodeIDs, vector<int> refineElemLabels);
	~FEMData();

	int readDataFromFile();

	//int GetFreeEdge(vector<EdgeNode>& freeEdges, vector<Node>& freeNodes, vector<vector<EdgeNode>>& allBoundarys);

	//void SortBoundaryEdge(const vector<EdgeNode>& freeEdges, vector<vector<EdgeNode>>& allBoundarys);
#ifdef _WINDOWS
	void setData(const DoubleMat& pos0, const UIntMat& connectM0);
	void getData(DoubleMat& pos0, UIntMat& connectM0);

	DoubleMat& getPos();
	UIntMat& getConnectM();
	UIntMat& getRefineConnectM();
#endif
	vector<EdgeNode>& getBeamElement();

private:
	string _filename;

#ifdef _WINDOWS
	DoubleMat pos;
	UIntMat connectM;
	UIntMat refineConnectM;
#endif
	vector<EdgeNode> beamElement;
};
#endif