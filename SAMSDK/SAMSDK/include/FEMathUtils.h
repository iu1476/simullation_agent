#ifndef FE_MATHUTILS_h
#define FE_MATHUTILS_h

#ifndef SAM_FOR_GCH
#include <windows.h>
#endif

#define SAM_DBL_MAX          1.0e+299 // max value
#define SAM_DBL_MIN         -1.0e+299// min positive value
#define SAM_TOL				 1.e-05;

//将点nodeCoordinates平移距离distance，得到target
void pointTranslate(double * target, const double * nodeCoordinates, const double * distance);

//将点nodeCoordinates绕轴（由point1指向point2）旋转角度angle，得到target
void pointRotate(double * target, const double * nodeCoordinates, const double * point1, const double * point2, const double angle);

//返回点point1和点point2之间的距离
//double version
double pointDistance(const double * point1, const double * point2);

//float version
float pointDistance(const float * point1, const float * point2);

//double version
double distance2PtUnsqrt(const double * p1, const double * p2);

//float version
float distance2PtUnsqrt(const float * p1, const float * p2);

//判断点point是否在线段point1->point2上
bool pointOnSegment(const double * point, const double * point1, const double * point2, const double intersectTolerance = 0.0009144);

//获得线段point1->point2和point3->point4的交点point
void intersectingPoint(double * point, const double * point1, const double * point2, const double * point3, const double * point4, const double intersectTolerance = 0.0009144);

//获得三角形point1->point2->point3的法向normal
void triangleNormal(float * normal, const float * point1, const float * point2, const float * point3);

//返回三维向量vector1和vector2的夹角
double vectorAngle(const float * vector1, const float * vector2);

//返回二维向量vector1和vector2的夹角
double vectorAnglePlane(const float * vector1, const float * vector2);

//获得经平移和旋转的变换矩阵MatrixReal
void transformationMatrix(const float * beamTVector, const float * n1, const float  transPosition[3], double MatrixReal[16]);

//获得源数据点sourcePoints和目标点targetPoints之间的关系矩阵
void mappedFieldRelationMatrix(double ** relationMatrix, double ** sourcePoints, const int & sourcePointNumber, double ** targetPoints, const int & targetPointNumber);

//计算两个向量的点积
static float dot(const float a[3], const float b[3]) {
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static double dot(const double a[3], const double b[3]) {
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

//p1,p2线段坐标，pt1,pt2,pt3三角面片点坐标，closestPoint三个点中离线与面的交点最近的点
int IntersectTriangleSurfaceWithLine(const float p1[3], const float p2[3], const float* pt1, const float* pt2, const float* pt3, float closestPoint[3], double& t);

int IntersectTriangleSurfaceWithLine(const float p1[3], const float p2[3], const float* pt1, const float* pt2, const float* pt3);

double Normalize(double v[3]);

void Cross(const double a[3], const double b[3], double c[3]);

void TwoLineIntersect(const float p1[3], const float p2[3], const float* pt1, const float* pt2, double closestPoint[3], double& t);

void DistanceBetween2LineSegments(const float l0[3], const float l1[3], const float* m0, const float* m1, double &distance);

double pointDistanceToLine(const float x[3], const float p1[3], const float p2[3], double &t, float closestPoint[3]);

//计算直线与面是否相交并返回交点坐标
bool IntersectPlaneWithLine(const float p1[3], const float p2[3], double n[3], double p0[3]);

void transformPointByVector(float p1[3], const float vec[3]);
#endif