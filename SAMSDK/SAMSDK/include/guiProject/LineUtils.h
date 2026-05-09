#ifndef _LINEUTILS_H
#define _LINEUTILS_H


#include <cmath>
#include <math.h>
#include <vector>
#include <cowList.T>
#include "GEOLine.h"
#include "GEOArcOfCircle.h"
#include "MeshRefineStrucUtils.h"

using namespace std;



class LineUtils
{
public:
	LineUtils();
	
	~LineUtils();
	
	// Rounding
	static bool Rounding(GEOLine Lin1, GEOLine Lin2, double radius, int nodesNum, vector<str_NODE>& Point,bool Edgecircle = false);
	static bool Rounding(GEOLine Lin1, GEOLine Lin2, double radius, int nodesNum, int& nodeID, cowList<str_NODE>& Point);
	static bool generateArcPoints(double angle, RE_COORDSYS localCoord, double radius, int nodesNum, vector<str_NODE>& Point);
	static bool calculateAngleByTwoVector(GEOPoint interLinP1, GEOPoint interLinP2, double& angle, RE_COORDSYS LocalCoord);
	//static bool calculateCircleCenter(GEOPoint P1, GEOPoint P2, GEOPoint P3, GEOVector zDir, RE_COORDSYS& localCoord,double(&CircleCenter)[3], double& R);
	//static bool threeNodesRounding(GEOPoint P1, GEOPoint P2, GEOPoint P3, int nodesNum, cowList<str_NODE>& Point);
	static bool ModifyMesh(vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData, GEOArcOfCircle& aArc, int numSplit);

	static bool isPointInSurface(GEOPoint point, vector<GEOPoint> surPoint);
	static bool isPointInTriangle(GEOPoint point, GEOPoint v0, const GEOPoint v1, const GEOPoint v2);

	static void test(vector<str_NODE>& allNodesData, vector<str_ELEMENT>& allElementsData);
	static void test2();
	
	static double angle(double center[3], double p[3]) 
	{
		return atan2(p[1] - center[1], p[0] - center[0]);
	}
	////倒圆
	//static void Rounding(Handle(Geom_TrimmedCurve) Curve1, Handle(Geom_TrimmedCurve) Curve2, Standard_Real radius, TopoDS_Edge& aEdge1,TopoDS_Edge& aEdge2,TopoDS_Edge& aEdge3);
	////static void Rounding(Handle(Geom_Curve) Curve1, Handle(Geom_Curve) Curve2, Standard_Real radius, TopoDS_Wire& myWireProfile);
	//static void Rounding(TopoDS_Edge& aEdge1, TopoDS_Edge& aEdge2, Standard_Real radius, TopoDS_Edge& aEdge3);
	//
	//
	////倒角
	//static void Chamfer(Handle(Geom_TrimmedCurve) Curve1, Handle(Geom_TrimmedCurve) Curve2, Standard_Real D1, Standard_Real D2, TopoDS_Edge& aEdge1, TopoDS_Edge& aEdge2, TopoDS_Edge& aEdge3);
	//static void Chamfer(TopoDS_Edge& aEdge1, TopoDS_Edge& aEdge2, Standard_Real D1, Standard_Real D2, TopoDS_Edge& aEdge3);
	//static void test(TopoDS_Wire& myWireProfile);
	////计算两条线交点
	//static void CalcTwoEdgeInter(TopoDS_Edge& aEdge1, TopoDS_Edge& aEdge2, gp_Pnt mPoint);
	////计算两条线的交点
	//static Standard_Real CalcTwoCurveInter(gp_Lin Lin1, gp_Lin Lin2, gp_XYZ& p1);
	////计算鼠标停留点是否在线段上
	//static bool CalPointAtLine(TopoDS_Edge& aEdge1, gp_Pnt mPoint);
	//
	////修剪功能
	//static void CutCurve(TopoDS_Edge& aEdge1, TopoDS_Edge& aEdge2);
	////延伸功能
	//static void ExtendCurve(TopoDS_Edge& aEdge1, TopoDS_Edge& aEdge2);
	////阵列
	////参数2 列数量，参数3 行数量，参数4 列间距，参数5 行间距
	//static void ARRAY(TopoDS_Edge& aEdge,Standard_Integer u, Standard_Integer v,Standard_Real m, Standard_Real n,
	//	Standard_Real X1, Standard_Real Y1, Standard_Real X2, Standard_Real Y2, QList<TopoDS_Shape>& allEdge);
	////获取线段的起始点坐标
	//static void getStartPoint(TopoDS_Edge& aEdge, gp_Pnt& StartPoint);

	////通过对角线的两点画矩形
	//static void createbox(Graphic3d_Vec2i& pnt1, Graphic3d_Vec2i& pnt2, TopoDS_Wire& myWireProfile);

	//gp_Pnt StartPoint;
private:

	int a;

	
};



#endif