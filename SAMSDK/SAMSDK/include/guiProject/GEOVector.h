#ifndef _GEOVECTOR_H_
#define _GEOVECTOR_H_


#include <cmath>
#include <math.h>
#include "GEOPoint.h"


using namespace std;

class GEOVector
{
public:
	GEOVector();
	GEOVector(double x, double y, double z);
	GEOVector(double adir[3]);
	GEOVector(GEOPoint sp, GEOPoint ep);
	~GEOVector();

	void operator = (GEOVector thePoint);
	void operator = (double adir[3]);
	double& operator [] (int index);

	double X();
	double Y();
	double Z();
	//向量加法
	GEOVector addition(GEOVector otherVector);

	//向量减法
	GEOVector subtraction(GEOVector otherVector);
	//向量模长
	double Length();
	//单位向量
	GEOVector unit();

	bool isEqual(GEOVector otherVector, double tol = 0.);
	bool isNull(double tol = 0.);
	// cross product
	GEOVector Crossed(GEOVector otherVector);

	//dot product
	double dotProduct(GEOVector otherVector);
	//向量角度
	double Angle(GEOVector otherVector);
	//向量乘以常数
	GEOVector scale(double scalar);

	void Reverse();

protected:

	double dir[3];
};


#endif