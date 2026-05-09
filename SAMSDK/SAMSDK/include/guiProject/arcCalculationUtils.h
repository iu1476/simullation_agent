#ifndef ARCCALCULATIONUTILS_H
#define ARCCALCULATIONUTILS_H

#include <cmath>
#include <math.h>
#include <cowList.T>
#include "GEOLine.h"
#include "MeshRefineStrucUtils.h"

using namespace std;

double computeAnglesFromCenter(double center[3], double p[3]);

void createLocalCoordinateSystem(GEOVector N, GEOPoint C, GEOPoint X, RE_COORDSYS& localCoord);

bool calculateCircleCenter(GEOPoint P1,
	GEOPoint P2,
	GEOPoint P3,
	GEOVector zDir,
	RE_COORDSYS& localCoord,
	double(&CircleCenter)[3],
	double& R);

bool generateArcPoints(double angle, 
	RE_COORDSYS localCoord, 
	double radius, 
	int nodesNum, 
	vector<str_NODE>& Point);

double calculateAngleByTwoVector(GEOPoint interLinP1, 
	GEOPoint interLinP2, 
	RE_COORDSYS LocalCoord);

bool calculateCircleCenter(GEOPoint P1, 
	GEOPoint P2, 
	GEOPoint P3, 
	GEOVector zDir, 
	RE_COORDSYS& localCoord, 
	double(&CircleCenter)[3], 
	double& R);

int calculateNumberOfSegmentsForOM(double meshSize, double radius, double angle);

bool calculateArcNodesForOM(GEOPoint point1, GEOPoint centerNode, int segment, double angle, vector<str_NODE>& arcNodes);

bool CircleHoleNodes(double radius, double meshSize, RE_COORDSYS LocalCoord, vector<str_NODE>& circleNodes);

bool RectangleHoleNodes(double height,
	double length, double meshSize, RE_COORDSYS LocalCoord, vector<str_NODE>& rectangleNodes);

bool RoundedRectangleHoleNodes(double height,
	double length, double radius, double meshSize, RE_COORDSYS LocalCoord, vector<str_NODE>& holeNodes);

bool ManHoleNodes(double length, double radius, double meshSize,
	RE_COORDSYS LocalCoord, vector<str_NODE>& holeNodes);



#endif