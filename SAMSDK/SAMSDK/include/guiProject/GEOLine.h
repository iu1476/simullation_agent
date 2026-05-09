#ifndef _GEOLINE_H_
#define _GEOLINE_H_


#include <cmath>
#include <math.h>
#include "GEOVector.h"
#include "GEOPoint.h"
#include "MeshRefineStrucUtils.h"


using namespace std;


class GEOLine
{
public:
	GEOLine();
	GEOLine(double spoint[3], double epoint[3]);
	GEOLine(GEOPoint spoint, GEOPoint epoint);
	GEOLine(str_NODE spoint, str_NODE epoint);
	GEOLine(GEOPoint spoint, GEOVector dir);
	~GEOLine();

	void setLinePoint(GEOPoint P1, GEOPoint P2);

	GEOVector Direction();
	double Length();

	bool isParallel(GEOLine otherLine);
	bool isCoplanar(GEOLine otherLine);

	bool isInLine(GEOPoint aPoint, double tol = 0.);

	bool GetintersectionPoint(GEOLine otherLine, GEOPoint & InterPoint, double tol = 5e-3);
	bool isBetween(GEOPoint& p, GEOPoint& p1, GEOPoint& p2, double epsilon = 5e-3);
	bool findIntersection(GEOLine otherLine, GEOPoint& intersection, double epsilon= 5e-3);
	GEOPoint StartPoint() { return startPoint; }
	const GEOPoint StartPoint() const { return startPoint; }
	GEOPoint EndPoint() { return endPoint; }
	const GEOPoint EndPoint() const { return startPoint; }

	int StartPointID() { return sPoint.NodeID; }
	int EndPointID() { return ePoint.NodeID; }

protected:

	GEOPoint startPoint;
	GEOPoint endPoint;

	str_NODE sPoint;
	str_NODE ePoint;
};



#endif