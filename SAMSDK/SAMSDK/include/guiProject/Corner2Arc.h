#ifndef _CORNER2ARC_H_
#define _CORNER2ARC_H_

//#pragma once

#include "CM2stdafx.h"
#include "MeshRefineUtils.h"
#include "Corner1ArcPlus.h"
#include <map>


using namespace std;


class Corner2Arc : public Corner1ArcPlus
{
public:
	Corner2Arc(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData);
	~Corner2Arc();

	bool create2Arc(int nodeID1, int nodeID2, int nodeID3, double tip, double extend);

};

#endif
