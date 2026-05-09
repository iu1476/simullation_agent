#ifndef _CORNERPARABOLA_H_
#define _CORNERPARABOLA_H_

//#pragma once

#include "CM2stdafx.h"
#include "MeshRefineUtils.h"
#include "CornerRefine.h"
#include <map>


using namespace std;


class CornerParabola : public CornerRefine
{
public:
	CornerParabola(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData);
	CornerParabola(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData, int centerNodeID, double circleCenter[3]);
	~CornerParabola();

	bool createParabola(int cornerNodeID, double circleCenter[3], double curVature, double cornerSize[4]);
	
	// create corner elements with divergent straight lines and arcs
	void createCornerElem(int cornerNodeID, double circleCenter[3], double curVature, double cornerSize[4], const RE_COORDSYS& localCoord, int& extendXStartNode, int& extendYStartNode);

	// Create elements on the extension line
	void createExtendElem(int cornerNodeID, const RE_COORDSYS& localCoord, int Axis, double extendTip, double extendLength, int extendXStartNode);

	void getNode2ParabolaDistance(const RE_COORDSYS & localCoord, double node1XYZ[3], int node2ID, const RE_Conic_Lines& conicLine, double& distance);

	void reviseCircleCenter(const RE_COORDSYS& localCoord, double circleCenter[3], double (&circleCenterRevise)[3]);

	void creatParallelParabola(const RE_COORDSYS& localCoord, int cornerNodeID, double circleCenter[3], RE_Lines centerCurve, const RE_Conic_Lines& conicLine, double curvature, int yNodeID, int xNodeID, double& createCurveCurvature, RE_Conic_Lines& aConicLine);
	//延长区域，X，Y轴起始节点ID
	int XStartNodeID, YStartNodeID;

};

#endif
