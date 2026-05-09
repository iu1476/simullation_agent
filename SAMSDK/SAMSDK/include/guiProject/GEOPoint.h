#ifndef _GEOPOINT_H_
#define _GEOPOINT_H_


#include <cmath>
#include <math.h>
#include "MeshRefineStrucUtils.h"

using namespace std;

class GEOPoint
{
public:
	GEOPoint();
	GEOPoint(double X, double Y, double Z);
	GEOPoint(double aXYZ[3]);
	GEOPoint(str_NODE point);
	~GEOPoint();

	void operator = (GEOPoint thePoint);
	void operator = (double aXYZ[3]);
	double& operator [] (int index);
	const double& operator [] (int index) const;

	double X();
	double Y();
	double Z();
	
	bool isEqual(GEOPoint otherPoint, double tol = 0.);

protected:

	double XYZ[3];
};


#endif