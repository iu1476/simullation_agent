#ifndef _GEOARCOFCIRCLE_H_
#define _GEOARCOFCIRCLE_H_


#include <cmath>
#include <math.h>
#include <vector>
#include "GEOVector.h"
#include "GEOPoint.h"


using namespace std;

// Rotate counterclockwise to form an arc
class GEOArcOfCircle
{
public:
	GEOArcOfCircle();
	GEOArcOfCircle(GEOPoint CP, GEOVector N, double R, GEOPoint P1, GEOPoint P2);
	~GEOArcOfCircle();

	bool isPointInside(GEOPoint aPoint, double tol = 0.);

	GEOPoint CP() { return CenterPoint; }
	GEOPoint SP() { return StartPoint; }
	GEOPoint EP() { return EndPoint; }

	bool splitToPoint(int num, vector<GEOPoint>& sPoint);

	GEOVector N() { return Normal; }

protected:

	GEOPoint CenterPoint, StartPoint, EndPoint;
	double Radius;
	GEOVector Normal;
};



#endif