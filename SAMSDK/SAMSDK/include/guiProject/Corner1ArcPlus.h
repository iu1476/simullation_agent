#ifndef _CORNER1ARCPLUS_H_
#define _CORNER1ARCPLUS_H_


#include "CM2stdafx.h"
#include "MeshRefineUtils.h"
#include "CornerRefine.h"
#include <SAMMeshEditTypes.h>
#include <map>


using namespace std;


class Corner1ArcPlus : public CornerRefine
{
public:
	Corner1ArcPlus(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData);
	Corner1ArcPlus(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData, int centerNodeID, double circleCenter[3]);
	Corner1ArcPlus(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData, const RE_COORDSYS& localCoord, int cornerNodeID, double circleCenter[3], double cornerSize[4]);
	~Corner1ArcPlus();

	bool create1ArcPlus(int cornerNodeID, double circleCenter[3], double cornerSize[4]);
	bool create1ArcPlus(const RE_COORDSYS& localCoord, int cornerNodeID, double circleCenter[3], double cornerSize[4]);
	// create corner elements with divergent straight lines and arcs
	bool createCornerElem(int cornerNodeID, double circleCenter[3], double cornerSize[4], const RE_COORDSYS& localCoord, int& extendXStartNode, int& extendYStartNode);

	// Create elements on the extension line
	void createExtendElem(int cornerNodeID, const RE_COORDSYS& localCoord, int Axis, double extendTip, double extendLength, int extendXStartNode);

	// 
	void createArc(int node1, int node2, int node3, int curve);

	void optimizeArcNodes(int cornerNodeID, double circleCenter[3], double cornerSize[4], const RE_COORDSYS& localCoord, const vector<int>& xNodeIDs, const vector<int>& yNodeIDs, vector<int>& xArcNodeIDs, vector<int>& yArcNodeIDs);

	bool calculateIntersectionPoint(double line1Start[3], double line1End[3], double line2Start[3], double line2End[3], Vector3D& P);

	//延长区域，X，Y轴起始节点ID
	int xXStartNodeID, yYStartNodeID;
};

#endif
