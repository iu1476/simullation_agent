#ifndef _CORNERREFINE_H_
#define _CORNERREFINE_H_

//#pragma once

#include "CM2stdafx.h"
#include "MeshRefineUtils.h"
#include <map>


using namespace std;


class CornerRefine
{
public:
	CornerRefine();
	CornerRefine(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData);
	CornerRefine(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData, int centerNodeID, double circleCenter[3]);
	
	~CornerRefine();

public:
	virtual bool create1ArcPlus(int cornerNodeID, double circleCenter[3], double cornerSize[4]);
	virtual bool create1ArcPlus(const RE_COORDSYS& localCoord, int cornerNodeID, double circleCenter[3], double cornerSize[4]);
	virtual bool create2Arc(int nodeID1, int nodeID2, int nodeID3, double tip, double extend);
	virtual bool create1ArcNega(int nodeID1, int nodeID2, int nodeID3);
	virtual bool createParabola(int cornerNodeID, double circleCenter[3], double curVature, double cornerSize[4]);
	virtual bool createFillet(int cornerNodeID, double circleCenter[3]);
	virtual bool startDiggingHole();
public:
	void initFEMData(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData);

	// create local coord by association nodes
	void createCoord(double N[3], str_NODE C, str_NODE X, RE_COORDSYS& localCoord);
	bool createCoord(int cornerNodeID, double circleCenter[3], RE_COORDSYS& localCoord);
	bool createCoord(double point1[3], double point2[3], double point3[3], RE_COORDSYS& localCoord);

	// change global coordinate to local
	bool globalToLocalCoordinate(const double globalOrigin[3], const RE_COORDSYS& localCoord, double(&localPoint)[3]);
	bool localToGlobalCoordinate(const double localPoint[3], const RE_COORDSYS& localCoord, double(&globalPoint)[3]);

	double calcuDistance(str_NODE nodeA, str_NODE nodeB);
	// Find Node IDs extend from the specified starting point on the coordinate axis of the local coordinate system
	// Axis must be specified as either "x"(0) or "y"(1)
	void findCornerEdgeNodes(int startNodeID, const RE_COORDSYS& localCoord, int Axis, double extendLength, vector<int>& extendNodeIDs);

	// 
	void moveNode(const RE_COORDSYS& localCoord, int Axis, int aNodeID, double localAxis);

	bool createQuadBy4Curve(RE_ARC_Lines arcLines1, RE_ARC_Lines arcLines2, RE_Lines Lines1, RE_Lines Lines2, str_ELEMENT& newElement,bool flip = true);
	bool createQuadBy4Curve(const RE_COORDSYS& localCoord, RE_Conic_Lines arcLines1, RE_Conic_Lines arcLines2, RE_Lines Lines1, RE_Lines Lines2, str_ELEMENT& newElement);
	bool createLineBy2Curve(RE_ARC_Lines arcLines1, RE_Lines aLines1, RE_Lines aLines2, str_ELEMENT& newElement);

	bool createPointBy2Curve(RE_ARC_Lines arcLines, RE_Lines aLines, str_NODE& aNode, double tol = 1.E-6);
	//bool createPointBy2Curve(RE_Conic_Lines conicLines, RE_Lines aLines, const RE_COORDSYS& localCoord, str_NODE& aNode, double tol = 1.E-6);
	bool createPointBy2Curve(const RE_COORDSYS& localCoord, RE_Conic_Lines conicLines, RE_Lines aLines, str_NODE& aNode, double tol = 1.E-6);
	bool createPointBy2CurveXY(const RE_COORDSYS& localCoord, RE_Conic_Lines conicLines, RE_Lines aLines, str_NODE& aNode, double tol = 1.E-6);

	bool createElemAtEdge(const vector<int>& extendNodeIDs, const vector<RE_Lines>& extendLines, const vector<RE_ARC_Lines>& arcLines,bool flip =true);
	bool createElemAtEdge(const RE_COORDSYS& localCoord, const vector<int>& extendNodeIDs, const vector<RE_Lines>& extendLines, const vector<RE_Conic_Lines>& arcLines);

	// create new nodes and elements
	void createNode(str_NODE& aNode);
	void createElement(str_ELEMENT& aElement);

	// delete elements and assigion nodes
	void deleteElementsAndNodes(const vector<str_ELEMENT>& elementsToDelete, const vector<str_NODE>& NodesToDelete);

	bool calculateCircleCenter(double A[3], double B[3], double radius, const RE_COORDSYS& localCoord, int axis, double(&centerXYZ)[3], bool inversion = false);
	bool calculateCircleCenter(double A[3], double B[3], double radius, double normalVector[3], double(&centerXYZ)[3], bool inversion = false);

#ifdef _WINDOWS
	// translatation model to CM2
	void translateToCM2V2(cm2::surfremesh_q4::mesher::data_type& data);

	// get new elements and nodes by hatch corner
	void getNewElementsNodes(cm2::surfremesh_q4::mesher::data_type& data);
#endif
	void getDeletedElementIDs(vector<int>& oldElementIDs);

protected:
	vector<str_NODE> _allNodesData;
	vector<str_ELEMENT> _allElementsData;

	vector<str_NODE> _addNodesData;
	vector<str_ELEMENT> _addElementsData;

	map<int, int> nodeMap;	//node id to index
	map<int, int> elemMap;	//element id to index

	int _nodeOffset;
	int _elementOffset;
	double _tolElement;

	vector<int> deletedElementIDs;
};

#endif
