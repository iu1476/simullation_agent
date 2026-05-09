#ifndef _MESHFUNCTIONUTILS_H
#define _MESHFUNCTIONUTILS_H


#include <cmath>
#include <math.h>
#include <vector>
#include <algorithm>
#include <cow2DArrayInt.h>
#include <g3dVector.h>
#include <bmeTypes.h>
#include <bmeMesh.h>
#include <iostream>
#include "MeshRefineStrucUtils.h"

using namespace std;




class MeshFunctionUtils
{
public:
	enum ElementType
	{
		Beam = 1 << 0,  // 0001
		Tri = 1 << 1,   // 0010
		Quad = 1 << 2   // 0100
	};

public:
	MeshFunctionUtils();

	~MeshFunctionUtils();

	static void getElemNormal(bmeMesh* objectMesh, const int elementIndexs, g3dVector& normal, double& area);

	static void getAssociatedElems(bmeMesh* objectMesh, const int elementIndexs, cowListInt& assElemIds);

	static void filterElements(bmeMesh* objectMesh, const cowListInt& allElem, ElementType type, cowListInt& elemIds);

private:
};


static MeshFunctionUtils::ElementType operator|(MeshFunctionUtils::ElementType a, MeshFunctionUtils::ElementType b) 
{
	return static_cast<MeshFunctionUtils::ElementType>(static_cast<int>(a) | static_cast<int>(b));
}

static MeshFunctionUtils::ElementType operator&(MeshFunctionUtils::ElementType a, MeshFunctionUtils::ElementType b)
{
	return static_cast<MeshFunctionUtils::ElementType>(static_cast<int>(a) & static_cast<int>(b));
}


#endif