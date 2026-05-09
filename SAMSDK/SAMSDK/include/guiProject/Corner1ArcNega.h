#ifndef _CORNER1ARCNega_H_
#define _CORNER1ARCNega_H_

//#pragma once

#include "CM2stdafx.h"
#include "MeshRefineUtils.h"
#include "Corner2Arc.h"
#include <map>


using namespace std;


class Corner1ArcNega : public Corner2Arc
{
public:
	Corner1ArcNega(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData);
	~Corner1ArcNega();

	bool create1ArcNega(int nodeID1, int nodeID2, int nodeID3);

	bool calcMidNodePostion(int nodeID1, int nodeID2, int nodeID3, int& midNodeID);
};

#endif
