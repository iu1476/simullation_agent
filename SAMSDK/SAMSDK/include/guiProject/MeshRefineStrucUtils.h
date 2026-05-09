
#ifndef _MESHREFINESTRUCUTILS_H_
#define _MESHREFINESTRUCUTILS_H_

#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;


// Node
struct str_NODE 
{
	int			NodeID;				// Node ID
	float		Node_xyz[3];		// Position

	str_NODE()
	{
		NodeID = -1;
		Node_xyz[0] = 0.;
		Node_xyz[1] = 0.;
		Node_xyz[2] = 0.;
	}

	str_NODE(const int& id, const float xyz[3])
	{
		NodeID = id;
		for (int i = 0; i < 3; i++)
			Node_xyz[i] = xyz[i];
		
	}

	str_NODE& operator=(const str_NODE& other) 
	{
		if (this != &other) 
		{ 
			this->NodeID = other.NodeID;
			for (int i = 0; i < 3; ++i) 
			{
				this->Node_xyz[i] = other.Node_xyz[i];
			}
		}
		return *this;
	}

	bool operator== (const str_NODE& other) const
	{
		return (this->NodeID == other.NodeID);
	}

	bool operator<(const str_NODE& other) const
	{
		return (this->NodeID < other.NodeID);
	}

	bool operator>(const str_NODE& other) const
	{
		return (this->NodeID > other.NodeID);
	}

};

struct str_EDGE
{
	int edgeID;                    // 边的ID
	str_NODE startNode;            // 边的起点
	str_NODE endNode;              // 边的终点
	double length;                 // 边的长度


	str_EDGE()
	{
		edgeID = -1;
		length = 0.0;
		// startNode和endNode会使用str_NODE的默认构造函数
	}

	str_EDGE(int id, const str_NODE& start, const str_NODE& end)
		: edgeID(id), startNode(start), endNode(end)
	{
		calculateLength();  // 自动计算长度
	}

	// 赋值运算符重载
	str_EDGE& operator=(const str_EDGE& other)
	{
		if (this != &other)
		{
			this->edgeID = other.edgeID;
			this->startNode = other.startNode;  // 使用str_NODE的赋值运算符
			this->endNode = other.endNode;      // 使用str_NODE的赋值运算符
			this->length = other.length;
		}
		return *this;
	}

	// 计算边的长度
	void calculateLength()
	{
		double dx = endNode.Node_xyz[0] - startNode.Node_xyz[0];
		double dy = endNode.Node_xyz[1] - startNode.Node_xyz[1];
		double dz = endNode.Node_xyz[2] - startNode.Node_xyz[2];
		length = std::sqrt(dx*dx + dy * dy + dz * dz);
	}

	// 获取边的方向向量
	void getDirectionVector(double dir[3])
	{
		dir[0] = endNode.Node_xyz[0] - startNode.Node_xyz[0];
		dir[1] = endNode.Node_xyz[1] - startNode.Node_xyz[1];
		dir[2] = endNode.Node_xyz[2] - startNode.Node_xyz[2];

		// 单位化
		if (length > 0) 
		{
			dir[0] /= length;
			dir[1] /= length;
			dir[2] /= length;
		}
	}

	// 检查点是否在边上（参数t在0-1之间）
	bool isPointOnEdge(const double point[3], double tolerance = 1e-6)
	{
		double dx = endNode.Node_xyz[0] - startNode.Node_xyz[0];
		double dy = endNode.Node_xyz[1] - startNode.Node_xyz[1];
		double dz = endNode.Node_xyz[2] - startNode.Node_xyz[2];

		// 如果边长为0，直接比较点坐标
		if (length < tolerance) 
		{
			double dist = std::sqrt(
				std::pow(point[0] - startNode.Node_xyz[0], 2) +
				std::pow(point[1] - startNode.Node_xyz[1], 2) +
				std::pow(point[2] - startNode.Node_xyz[2], 2));
			return dist < tolerance;
		}

		// 计算参数t
		double t = 0.0;
		if (std::abs(dx) > tolerance) 
		{
			t = (point[0] - startNode.Node_xyz[0]) / dx;
		}
		else if (std::abs(dy) > tolerance) 
		{
			t = (point[1] - startNode.Node_xyz[1]) / dy;
		}
		else if (std::abs(dz) > tolerance) 
		{
			t = (point[2] - startNode.Node_xyz[2]) / dz;
		}
		else {
			return false; // 边长为0但之前没检测到
		}

		// 检查点是否在边上
		if (t >= 0.0 && t <= 1.0) 
		{
			double checkX = startNode.Node_xyz[0] + t * dx;
			double checkY = startNode.Node_xyz[1] + t * dy;
			double checkZ = startNode.Node_xyz[2] + t * dz;

			double dist = std::sqrt(
				std::pow(point[0] - checkX, 2) +
				std::pow(point[1] - checkY, 2) +
				std::pow(point[2] - checkZ, 2));

			return dist < tolerance;
		}

		return false;
	}
};

// Element
struct str_ELEMENT 
{
	int	ElemID;			// Element ID
	std::vector<int> NodeID; // Element Node ID

							 //int PropID;         // Prop add
							 //int	MatID;			// Material ID
							 //
							 //float  BarVector[3];//cbar,cbeam vector
							 //float  Offset1[3];  //Node1 offset
							 //float  Offset2[3];  //Node2 offset

	str_ELEMENT()
	{
		ElemID = -1;
		NodeID.clear();
		/*PropID = -1;
		MatID = -1;*/
	}

	str_ELEMENT(int id, const vector<int>& nodes)
	{
		ElemID = id;
		NodeID = nodes;
	}

	bool operator== (const str_ELEMENT& other) const
	{
		return (this->ElemID == other.ElemID);
	}

	bool operator> (const str_ELEMENT& other) const
	{
		return (this->ElemID > other.ElemID);
	}

	bool operator< (const str_ELEMENT& other) const
	{
		return (this->ElemID < other.ElemID);
	}
};

class Vector3D
{
public:

	double x, y, z;

	Vector3D(double x = 0.0, double y = 0.0, double z = 0.0) : x(x), y(y), z(z) {}
	Vector3D(const str_NODE& node) : x(node.Node_xyz[0]), y(node.Node_xyz[1]), z(node.Node_xyz[2]) {}
	Vector3D(const double A[3]) : x(A[0]), y(A[1]), z(A[2]) {}

	Vector3D operator+(const Vector3D& other) const
	{
		return Vector3D(x + other.x, y + other.y, z + other.z);
	}


	Vector3D operator-(const Vector3D& other) const
	{
		return Vector3D(x - other.x, y - other.y, z - other.z);
	}

	Vector3D operator*(double scalar) const
	{
		return Vector3D(x * scalar, y * scalar, z * scalar);
	}

	Vector3D cross(const Vector3D& other) const
	{
		return Vector3D(
			y * other.z - z * other.y,
			z * other.x - x * other.z,
			x * other.y - y * other.x
		);
	}

	double dot(const Vector3D& other) const
	{
		return x * other.x + y * other.y + z * other.z;
	}

	double length() const
	{
		return std::sqrt(x * x + y * y + z * z);
	}

	Vector3D normalize() const
	{
		double len = length();
		if (len == 0) {
			throw std::runtime_error("Cannot normalize a zero vector");
		}
		return Vector3D(x / len, y / len, z / len);
	}
};

struct Edge 
{
	int startID, endID;
	Edge(int a, int b) : startID(a), endID(b) {}
	bool operator==(const Edge& other) const 
	{
		return (startID == other.startID && endID == other.endID) || (startID == other.endID && endID == other.startID);
	}
	
};

struct EdgeNode
{
	int startNodeID;
	int endNodeID;
	double edgeLength;
	EdgeNode()
	{
		startNodeID = endNodeID = -1;
		edgeLength = -1;
	}

	bool operator== (const EdgeNode& other) const
	{
		return (this->startNodeID == other.startNodeID && this->endNodeID == other.endNodeID) || (this->startNodeID == other.endNodeID && this->endNodeID == other.startNodeID);
	}

	bool operator< (const EdgeNode& other) const
	{
		int min1 = std::min(this->startNodeID, this->endNodeID);
		int min2 = std::min(other.startNodeID, other.endNodeID);
		int max1 = std::max(this->startNodeID, this->endNodeID);
		int max2 = std::max(other.startNodeID, other.endNodeID);

		if (min1 == min2)
			return max1 < max2;
		else
			return min1 < min2;
	}

	bool operator> (const EdgeNode& other) const
	{
		int min1 = std::min(this->startNodeID, this->endNodeID);
		int min2 = std::min(other.startNodeID, other.endNodeID);
		int max1 = std::max(this->startNodeID, this->endNodeID);
		int max2 = std::max(other.startNodeID, other.endNodeID);

		if (min1 == min2)
			return max1 > max2;
		else
			return min1 > min2;
	}

};


struct Node
{
	int NodeID;
	int NodeIndex;
	double NodeXYZ[3];
	Node()
	{
		NodeIndex = -1;
		NodeID = -1;
		NodeXYZ[0] = NodeXYZ[1] = NodeXYZ[2] = 0.;
	}

	bool operator== (const Node& other) const
	{
		return (this->NodeID == other.NodeID && this->NodeID >= 0);
	}

	bool operator<(const Node& other) const
	{
		return (this->NodeID < other.NodeID);
	}

	bool operator>(const Node& other) const
	{
		return (this->NodeID > other.NodeID);
	}

	int getNodeIndex()
	{
		if (NodeIndex < 0)
			return NodeID;
		else
			return NodeIndex;
	}

	bool isEqual(const Node& other, double tol = 0.)
	{
		for (int i = 0; i < 3; i++)
		{
			if (abs(NodeXYZ[i] - other.NodeXYZ[i]) > tol)
				return false;
		}

		return true;
	}

};


typedef struct tag_COORDSYS {
	int      nCoordId;
	double		arTrans[3][3];
} RE_COORDSYS;


typedef struct tag_Lines {
	int      nLineId;
	double	 startXYZ[3];
	double	 endXYZ[3];

	tag_Lines()
	{
		nLineId = 0;
		for (int k = 0; k < 3; k++)
		{
			startXYZ[k] = 0.;
			endXYZ[k] = 0.;
		}
	}
} RE_Lines;


typedef struct tag_ARC_Lines {
	int      nLineId;
	double	 startXYZ[3];
	double	 endXYZ[3];
	double	 radius;
	double	 centerXYZ[3];

	tag_ARC_Lines()
	{
		nLineId = 0;
		radius = 0.;
		for (int k = 0; k < 3; k++)
		{
			startXYZ[k] = 0.;
			endXYZ[k] = 0.;
			centerXYZ[k] = 0.;
		}
	}
} RE_ARC_Lines;


typedef struct tag_Conic_Lines {
	int      nLineId;
	double	 startXYZ[3];
	double	 endXYZ[3];
	double	 panelPointXYZ[3];
	double	 rho;

	tag_Conic_Lines()
	{
		nLineId = 0;
		rho = 0.5;
		for (int k = 0; k < 3; k++)
		{
			startXYZ[k] = 0.;
			endXYZ[k] = 0.;
			panelPointXYZ[k] = 0.;
		}
	}
} RE_Conic_Lines;




#endif
