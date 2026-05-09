#ifndef _GEOUTILS_H_
#define _GEOUTILS_H_


#include <cmath>
#include <math.h>
#include <vector>
#include "GEOVector.h"
#include "GEOPoint.h"
#include "GEOLine.h"
#include "MeshRefineStrucUtils.h"


using namespace std;


void createCoord(GEOVector N, GEOPoint C, GEOPoint X, RE_COORDSYS& localCoord);

bool globalToLocalCoordinate(const double globalOrigin[3], const RE_COORDSYS& localCoord, double(&localPoint)[3]);
bool localToGlobalCoordinate(const double localPoint[3], const RE_COORDSYS& localCoord, double(&globalPoint)[3]);
double distanceBetweenTwoPoints(const double P1[3], const double P2[3]);
bool globalToLocalCoordinate(GEOPoint pPoint, const RE_COORDSYS& localCoord, double(&localPoint)[3]);
bool localToGlobalCoordinate(GEOPoint pPoint, const RE_COORDSYS& localCoord, double(&globalPoint)[3]);

/**
 * @brief Calculates the intersection point of two line segments (L1 and L2)
 *
 * This function computes the intersection point of two finite line segments.
 * The intersection point must lie on both segments to be considered valid.
 *
 * @param L1 First line segment
 * @param L2 Second line segment
 * @param[out] P The calculated intersection point (if it exists and lies on both segments)
 * @return true if a valid intersection point exists and lies on both segments, false otherwise
 */
bool calculateIntersectionPoint(GEOLine L1, GEOLine L2, GEOPoint& P, bool segmentsOnly =true);

/**
 * @brief Calculates the intersection point between a segment (P1-P2) and a line segment L1
 *
 * This function computes the intersection point between the segment formed by points P1 and P2
 * and the line segment L1. The parameter IncludingEndpoints controls whether endpoints of L1
 * are considered valid intersection points.
 *
 * @param[in] P1 First point defining the segment
 * @param[in] P2 Second point defining the segment
 * @param[in] L1 The line segment to check for intersection
 * @param[out] P The calculated intersection point (if it exists and meets the criteria)
 * @param[in] IncludingEndpoints If true, endpoints of L1 are considered valid intersection points
 * @return true if a valid intersection point exists, false otherwise
 */
//todo 后续增加默认情况包括延长线
bool intersectionNodeInLine(GEOPoint P1, GEOPoint P2, GEOLine L1,
	GEOPoint& P, bool IncludingEndpoints = true);

int nodeOnSegment(const str_NODE node, const str_NODE nodeStart, const str_NODE nodeEnd, double epsilon = 0.005);

/*The four parameters are respectively : 
   * @param the vector(point) to be rotated, 
   * @param the rotation radian, 
   * @param the unit vector of the rotation axis, 
   * @param and the start point of the rotation axis
 */
str_NODE rotatePoint(GEOVector RotationV, double theta, GEOVector NormalV, GEOVector lineOrigin);

str_NODE rotatePoint(str_NODE point, double angle, str_NODE startPoint, str_NODE endPoint);

#endif