#ifndef _DIGGINGHOLE_H_
#define _DIGGINGHOLE_H_

//#pragma once

#include "CM2stdafx.h"
#include "MeshRefineUtils.h"
#include "CornerRefine.h"
#include <map>

using namespace std;

class DiggingHole : public CornerRefine
{
public:
	DiggingHole(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData, const vector<str_NODE>& holeNodesData, const int numCircle, const double range = 3.);
	~DiggingHole();

	bool startDiggingHole();

	void getAllElemInRegion(const RE_COORDSYS& localCoord, vector<str_ELEMENT>& allElemInBigRegion, vector<str_ELEMENT>& elemInRegion, vector<str_ELEMENT>& allElemInPlane);
#ifdef _WINDOWS
	bool meshHole(const vector<vector<str_NODE>>& outsideNode, const vector<str_NODE>& insideNode, const RE_COORDSYS& localCoord, cm2::quadmesh_iso::mesher::data_type& meshdata);
#endif
	bool checkSameWiseWithHole(const vector<str_NODE>& outsideNode, const vector<str_NODE>& insideNode, const RE_COORDSYS& localCoord);

	bool isClockwiseXY(const vector<str_NODE>& points, const RE_COORDSYS& localCoord);

private:
	vector<str_NODE> _holeNodeData;
	double _centerXYZ[3];
	double _radius;
	int _numCircle;
	double _range;
	double _tol;

};
#endif
