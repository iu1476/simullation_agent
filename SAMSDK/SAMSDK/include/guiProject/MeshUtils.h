#ifndef _MESHUTILS_H
#define _MESHUTILS_H


#include <cmath>
#include <math.h>
#include <vector>
#include <algorithm>
#include "MeshRefineStrucUtils.h"

using namespace std;




// tree node for element nodes
struct treeNode
{
	std::vector<str_NODE*> cells;
	treeNode* children[8];
	double xMin, xMax, yMin, yMax, zMin, zMax;

	int level;

	treeNode()
	{
		cells.clear();
		for (int i = 0; i < 8; ++i)
		{
			children[i] = nullptr;
		}
		level = 0;
		xMin = yMin = zMin = 1.0E32;
		xMax = yMax = zMax = -1.0E32;
	}

	treeNode(double tmpXMin, double tmpXMax, double tmpYMin, double tmpYMax, double tmpZMin, double tmpZMax)
	{
		cells.clear();
		for (int i = 0; i < 8; ++i)
		{
			children[i] = nullptr;
		}

		xMin = tmpXMin;
		xMax = tmpXMax;
		yMin = tmpYMin;
		yMax = tmpYMax;
		zMin = tmpZMin;
		zMax = tmpZMax;

		level = 0;
	}

	// whether the node is in the range
	bool contains(str_NODE* point)
	{
		return point->Node_xyz[0] >= xMin && point->Node_xyz[0] <= xMax &&
			point->Node_xyz[1] >= yMin && point->Node_xyz[1] <= yMax &&
			point->Node_xyz[2] >= zMin && point->Node_xyz[2] <= zMax;
	}

	// Judging whether two rectangular spaces intersect
	bool intersects(treeNode* other, double tol = 0.) 
	{
		if (tol == 0.)
		{
			tol = min(min(abs(xMax - xMin) / 1000., abs(yMax - yMin) / 1000.), abs(zMax - zMin) / 1000.);
			if (tol > 1.0e10)
				tol = 0.;
		}

		return !(other->xMin - tol > xMax || other->xMax + tol < xMin ||
			other->yMin - tol > yMax || other->yMax + tol < yMin ||
			other->zMin - tol > zMax || other->zMax + tol < zMin);
	}

	// get all the node in the range
	vector<str_NODE*> queryRange(treeNode* range)
	{
		vector<str_NODE*> pointsInRange;
		pointsInRange.clear();
		if (!intersects(range)) 
		{
			return pointsInRange;
		}

		if (children[0] != nullptr)
		{
			for (int i = 0; i < 8; ++i)
			{
				auto childPoints = children[i]->queryRange(range);
				pointsInRange.insert(pointsInRange.end(), childPoints.begin(), childPoints.end());
			}
		}
		else
		{
			for (const auto cell : cells)
			{
				if (range->contains(cell))
				{
					pointsInRange.push_back(cell);
				}
			}

		}

		return pointsInRange;
	}

};



// Octree class for nodes
class Octree 
{
private:
	treeNode* root;
	double tol;

public:
	Octree(double minX, double maxX, double minY, double maxY, double minZ, double maxZ);
	~Octree();

	// find the tree Node child index, and insert a cell
	void insert(str_NODE* cell, treeNode* node);

	// find the parent tree node of the cell
	treeNode* findParent(str_NODE* cell, treeNode* node);

	// find the tree Leaf node of the cell
	treeNode* findLeafNode(str_NODE* cell, treeNode* node);

	// destroy the tree node
	void destroyTree(treeNode* node);

	// Get the index of the child nodes to which the grid cell belongs
	int getChildIndex(str_NODE* cell, treeNode* node);

	// get the root of the Octree
	treeNode* getRoot() const;

private:
	// Determine whether grid cells are within tree Node
	bool isInNode(str_NODE* cell, treeNode* node);

	// split tree Node to sub tree Node
	void splitNode(treeNode* node);

	// Reassign grid cells in nodes
	void redistributeCells(treeNode* node);
};


struct str_OElement
{
	int elemID;
	double xMin, xMax, yMin, yMax, zMin, zMax;
	str_OElement()
	{
		elemID = -1;
		xMin = yMin = zMin = 1.E32;
		xMax = yMax = zMax = -1.E32;
	}

	bool operator== (const str_OElement& other) const
	{
		return (this->elemID == other.elemID && this->elemID != -1);
	}

	bool operator<(const str_OElement& other) const
	{
		return (this->elemID < other.elemID);
	}

	bool operator>(const str_OElement& other) const
	{
		return (this->elemID > other.elemID);
	}

	double intersectsArea(const str_OElement* other, int& priority)
	{
		priority = 4;
		double tempXMin, tempXMax, tempYMin, tempYMax, tempZMin, tempZMax;
		tempXMin = max(xMin, other->xMin);
		tempXMax = min(xMax, other->xMax);
		tempYMin = max(yMin, other->yMin);
		tempYMax = min(yMax, other->yMax);
		tempZMin = max(zMin, other->zMin);
		tempZMax = min(zMax, other->zMax);

		double tolX, tolY, tolZ;
		tolX = tempXMax - tempXMin;
		tolY = tempYMax - tempYMin;
		tolZ = tempZMax - tempZMin;
		if (tolX < 0. || tolY < 0. || tolZ < 0.)
			return 0.;

		if (tolX == 0.)
		{
			if (tolY == 0.)
			{
				if (tolZ == 0.)
					return 0.;
				else
				{
					priority = 3;
					return tolZ;
				}
			}
			else
			{
				if (tolZ == 0.)
				{
					priority = 3;
					return tolY;
				}
				else
				{
					priority = 2;
					return tolY * tolZ;
				}
			}
		}
		else
		{
			if (tolY == 0.)
			{
				if (tolZ == 0.)
				{
					priority = 3;
					return tolX;
				}
				else
				{
					priority = 2;
					return tolX * tolZ;
				}
			}
			else
			{
				if (tolZ == 0.)
				{
					priority = 2;
					return tolX * tolY;
				}
				else
				{
					priority = 1;
					return tolX * tolY * tolZ;
				}
			}
		}
	}
};


// tree node for element
struct treeNodeForElement
{
	std::vector<str_OElement*> cells;
	treeNodeForElement* children[8];
	double xMin, xMax, yMin, yMax, zMin, zMax;
	double _tol;
	int level;

	treeNodeForElement()
	{
		cells.clear();
		for (int i = 0; i < 8; ++i)
		{
			children[i] = nullptr;
		}

		level = 0;
		xMin = yMin = zMin = 1.0E32;
		xMax = yMax = zMax = -1.0E32;

		_tol = 1.e-6;
	}

	treeNodeForElement(double tmpXMin, double tmpXMax, double tmpYMin, double tmpYMax, double tmpZMin, double tmpZMax)
	{
		cells.clear();
		for (int i = 0; i < 8; ++i)
		{
			children[i] = nullptr;
		}

		xMin = tmpXMin;
		xMax = tmpXMax;
		yMin = tmpYMin;
		yMax = tmpYMax;
		zMin = tmpZMin;
		zMax = tmpZMax;

		double tolX, tolY, tolZ;
		tolX = abs(xMax - xMin) / 1000.;
		tolY = abs(yMax - yMin) / 1000.;
		tolZ = abs(zMax - zMin) / 1000.;
		if (tolX == 0.)
		{
			if (tolY == 0.)
			{
				if (tolZ == 0.)
					_tol = 0.;
				else
					_tol = tolZ;
				
			}
			else
			{
				if (tolZ == 0.)
					_tol = tolY;
				else
					_tol = min(tolY, tolZ);
			}
		}
		else
		{
			if (tolY == 0.)
			{
				if (tolZ == 0.)
					_tol = tolX;
				else
					_tol = min(tolX, tolZ);

			}
			else
			{
				if (tolZ == 0.)
					_tol = min(tolX, tolY);
				else
					_tol = min(min(tolX, tolY), tolZ);
			}
		}

		level = 0;

		if (_tol > 1.0e10)
			_tol = 1.e-6;
	}

	// whether the element is in the range
	bool contains(str_OElement* aElement)
	{
		return aElement->xMin + _tol >= xMin && aElement->xMax - _tol <= xMax &&
			aElement->yMin + _tol >= yMin && aElement->yMax - _tol <= yMax &&
			aElement->zMin + _tol >= zMin && aElement->zMax - _tol <= zMax;
	}

	// Judging whether two rectangular spaces intersect
	bool intersects(str_OElement* aElement)
	{
		//if (_tol == 0.)
		//{
		//	_tol = min(min(abs(xMax - xMin) / 1000., abs(yMax - yMin) / 1000.), abs(zMax - zMin) / 1000.);
		//	if (_tol > 1.0e10)
		//		_tol = 0.;
		//}

		return !(aElement->xMin - _tol > xMax || aElement->xMax + _tol < xMin ||
			aElement->yMin - _tol > yMax || aElement->yMax + _tol < yMin ||
			aElement->zMin - _tol > zMax || aElement->zMax + _tol < zMin);
	}

	double intersectsArea(const str_OElement* aElement, int& priority)
	{
		priority = 4;
		double tempXMin, tempXMax, tempYMin, tempYMax, tempZMin, tempZMax;
		tempXMin = max(xMin, aElement->xMin);
		tempXMax = min(xMax, aElement->xMax);
		tempYMin = max(yMin, aElement->yMin);
		tempYMax = min(yMax, aElement->yMax);
		tempZMin = max(zMin, aElement->zMin);
		tempZMax = min(zMax, aElement->zMax);

		double tolX, tolY, tolZ;
		tolX = tempXMax - tempXMin;
		tolY = tempYMax - tempYMin;
		tolZ = tempZMax - tempZMin;
		if (tolX < 0. || tolY < 0. || tolZ < 0.)
			return 0.;

		if (tolX == 0.)
		{
			if (tolY == 0.)
			{
				if (tolZ == 0.)
					return 0.;
				else
				{
					priority = 3;
					return tolZ;
				}
			}
			else
			{
				if (tolZ == 0.)
				{
					priority = 3;
					return tolY;
				}
				else
				{
					priority = 2;
					return tolY * tolZ;
				}
			}
		}
		else
		{
			if (tolY == 0.)
			{
				if (tolZ == 0.)
				{
					priority = 3;
					return tolX;
				}
				else
				{
					priority = 2;
					return tolX * tolZ;
				}
			}
			else
			{
				if (tolZ == 0.)
				{
					priority = 2;
					return tolX * tolY;
				}
				else
				{
					priority = 1;
					return tolX * tolY * tolZ;
				}
			}
		}
	}

	//// get all the elements in the range
	//vector<str_OElement*> queryRange(treeNodeForElement* range)
	//{
	//	vector<str_OElement*> pointsInRange;
	//	pointsInRange.clear();
	//	if (!intersects(range))
	//	{
	//		return pointsInRange;
	//	}

	//	if (children[0] != nullptr)
	//	{
	//		for (int i = 0; i < 8; ++i)
	//		{
	//			auto childPoints = children[i]->queryRange(range);
	//			pointsInRange.insert(pointsInRange.end(), childPoints.begin(), childPoints.end());
	//		}
	//	}
	//	else
	//	{
	//		for (const auto cell : cells)
	//		{
	//			if (range->contains(cell))
	//			{
	//				pointsInRange.push_back(cell);
	//			}
	//		}

	//	}

	//	return pointsInRange;
	//}

};



// Octree class for elements
class OctreeForElement
{
private:
	treeNodeForElement* root;

public:
	OctreeForElement(double minX, double maxX, double minY, double maxY, double minZ, double maxZ);
	~OctreeForElement();

	// find the tree Node child index, and insert a cell
	void insert(str_OElement* cell, treeNodeForElement* node);

	//// find the parent tree node of the cell
	//vector<treeNodeForElement*> findParent(str_OElement* cell, treeNodeForElement* node);

	// find the tree Leaf node of the cell
	vector<treeNodeForElement*> findLeafNode(str_OElement* cell, treeNodeForElement* node);

	// find the tree Leaf node elements of the cell
	vector<str_OElement*> findLeafNodeElement(str_OElement* cell, treeNodeForElement* node);


	// destroy the tree node
	void destroyTree(treeNodeForElement* node);

	//// Get the index of the child nodes to which the grid cell belongs
	//int getChildIndex(str_OElement* cell, treeNodeForElement* node);

	// get the root of the Octree
	treeNodeForElement* getRoot() const;

	// remove a cell from the leaf node
	void removeCell(str_OElement* cell, treeNodeForElement* node);

private:
	//// Determine whether grid cells are within tree Node
	//bool isInNode(str_OElement* cell, treeNodeForElement* node);

	// split tree Node to sub tree Node
	void splitNode(treeNodeForElement* node);

	// Reassign grid cells in nodes
	void redistributeCells(treeNodeForElement* node);
};





#endif