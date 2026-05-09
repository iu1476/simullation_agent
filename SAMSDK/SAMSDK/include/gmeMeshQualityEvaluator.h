/* -*- mode: c++ -*- */
#ifndef gmeMeshQualityEvaluator_h
#define gmeMeshQualityEvaluator_h

//
// Includes
//
// Begin local includes
#include <typTypeTag.h>
#include <gmeTypes.h>
#include <omuVarrayInt.h>
// End local includes

//
// Forward declarations
//
class bmeNodeData;
class bmeElementData;
class bmeElementClass;
class gslVector;
class shpShape;

typedef  float  mshCoordArray[3];

//
// Class declaration
//
class gmeMeshQualityEvaluator
{

public:

	// Constructors, Destructor
	gmeMeshQualityEvaluator();
	gmeMeshQualityEvaluator(gmeMeshQualityEvaluator& orig);

	// defualt constructor. Only a shallow copy of the  msh_MeshElementArray 
	// is applied and therefore it is not destructed here.
	gmeMeshQualityEvaluator(const bmeElementData&);
	~gmeMeshQualityEvaluator();

	//
	// Update the arrays of quality criteria for ALL elements.
	// Assumption: the nodal coordinate and the elements stored are
	//             consistent; it is not verified
	void UpdateQualityMetrics(const bmeNodeData& nodes,
		gmeMQMType criteria,
		qint8 space_dim = 3);


	//
	// Update the arrays of quality criteria for the elements in the given
	// array of element's classes
	// Assumption: the nodal coordinate and the elements stored are
	//             consistent; it is not verified
	void UpdateQualityMetrics(const bmeElementClass** elem_classes,
		const uint num_elem_class,
		const bmeNodeData& nodes,
		gmeMQMType criteria,
		qint8 space_dim = 3);


	//
	// Update the quality criteria. connectivity is an array of 5*num_elem.
	// Each field 5*i contains the number of nodes in element (4 or 3) followed
	// by the connectivity of the element
	//
	void UpdateQualityMetrics(const int* connectivity,
		const uint num_elem,
		const bmeNodeData& nodes,
		gmeMQMType criteria,
		qint8 space_dim = 3);


	void UpdateAngDevAtNodes(const bmeNodeData& nodes);


	// the method retuns the worst angular deviation when node_id is moved.
	// It also returns the four angles at the nodes plus the worst angle of 
	// the element
	float EvaluateAngDevAtNodesQuad(const uint elem_id,
		const uint node_id,
		const bmeNodeData& nodes,
		float* ang_dev);


	float EvaluateAngDevAtNodesQuad(const uint elem_id,
		const uint node_id,
		const int* connectivity,
		const bmeNodeData& nodes,
		float* ang_dev);

	float EvaluateAngDevAtNodesTri(const uint elem_id,
		const uint node_id,
		const bmeNodeData& nodes,
		float* ang_dev);

	float EvaluateAngDevAtNodesTri(const uint elem_id,
		const uint node_id,
		const int* connectivity,
		const bmeNodeData& nodes,
		float* ang_dev);

	float EvaluateAspectRatio(uint elem_index,
		const bmeNodeData& nodes,
		qint8 space_dim = 3);

	float EvaluateAspectRatio(const int* connectivity,
		const uint elem_pos,
		const bmeNodeData& nodes,
		qint8 space_dim = 3);

	float EvaluateAngularDeviation(uint elem_index,
		const bmeNodeData& nodes,
		qint8 space_dim = 3);


	float EvaluateAngularDeviation(const int* connectivity,
		const uint elem_pos,
		const bmeNodeData& nodes,
		qint8 space_dim = 3);

	float EvaluateAngularDeviation(uint elem_index,
		uint node_id,
		const bmeNodeData& nodes,
		qint8 space_dim = 3);

	//
	// Get some area and center of elements
	//
	bool ComputeAreaAndCenter(uint elem_index,
		const bmeNodeData& nodes,
		bool space2D,
		float& area,
		float& x,
		float& y,
		float& z) const;

	void ComputeAreaAndCenterTri(const int* connectivity,
		const bmeNodeData& nodes,
		bool space2D,
		float& area,
		float& x,
		float& y,
		float& z) const;

	void ComputeAreaAndCenterQuad(const int* connectivity,
		const bmeNodeData& nodes,
		bool space2D,
		float& area,
		float& x,
		float& y,
		float& z) const;

	void ComputeAreaTri(const int* connectivity,
		const bmeNodeData& nodes,
		bool space2D,
		float& area) const;

	void ComputeAreaQuad(const int* connectivity,
		const bmeNodeData& nodes,
		bool space2D,
		float& area) const;

	void ComputeCenterTri(const int* connectivity,
		const bmeNodeData& nodes,
		float& x,
		float& y,
		float& z) const;

	void ComputeCenterQuad(const int* connectivity,
		const bmeNodeData& nodes,
		float& x,
		float& y,
		float& z) const;

	void ComputeAreaAndRadiusTri(const int* connectivity,
		const bmeNodeData& nodes,
		bool space2D,
		float& area,
		float& radius) const;

	void ComputeRadiusTri(const int* connectivity,
		const bmeNodeData& nodes,
		bool space2D,
		float area,
		float& radius) const;

	void ComputeVolumeTet(const int* connectivity,
		const bmeNodeData& nodes,
		float& volume) const;

	void ComputeRadiusTet(const int* connectivity,
		const bmeNodeData& nodes,
		float volume,
		float& radius) const;

	// set quality metric
	void SetQualityMetric(const float metric,
		gmeMQMType criteria,
		uint element_index);

	void SetAspectRatio(uint element_index,
		const float metric);

	void SetAngularDeviation(uint element_index,
		const float metric);

	void SetNodalAngDev(const uint element_index,
		const uint pos,
		const float* metric);

	void SetGeomDeviationFactor(uint element_index,
		const float metric);
	void SetShapeFactor(uint element_index,
		const float metric);
	void SetSmallAngle(uint element_index,
		const float metric);
	void SetLargeAngle(uint element_index,
		const float metric);

	// get quality metrics
	float* GetQualityMetrics(gmeMQMType type) const;
	float* AspectRatio() const;
	float* AngularDeviation() const;
	float* GeomDeviationFactor() const;
	float* ShapeFactor() const;
	float* SmallAngle() const;
	float* LargeAngle() const;
	float* ShortestElemEdge() const;
	float* NodalAngDev() const { return nodalAngDev; }

	float GetAngularDeviation(const uint elem_id) const { return angularDeviation[elem_id]; }
	float GetAngDevAtNodeQuad(const uint elem_id,
		const uint node_id) const;

protected:

private:

	float* aspectRatio; // 0, 0
	float* angularDeviation; // 8, 1
	float* shapeFactor; // 16, 2
	float* geomDeviationFactor; // 24, 3
	float* smallAngle; // 32, 4
	float* largeAngle; // 40, 5

	// supported for quads and tri only. Size of the array num elements times 
	// four.
	float* nodalAngDev; // 48, 6


	// the following is computed within the method to compute aspect ratios.
	float* shortestElemEdge, * longestElemEdge; // 56, 7; 64, 8

	// a pointer to the array of elements. A shallow copy is applied to
	// this array  So don't delete it
	const bmeElementData* elements; // 72, 9

	//
	// Private Methods
	//

	// 
	// methods to update the aspect ratio of a given element
	// 
	void UpdateAspectRatio(const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateAspectRatio(const bmeElementClass** elem_classes,
		const uint num_elem_class,
		const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateAspectRatio(const int* connectivity,
		const uint num_elem,
		const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateAspectRatio(const int* connectivity,
		const bmeNodeData& nodes,
		const uint element_index,
		qint8 space_dim);

	void UpdateAspectRatio(const bmeElementClass* this_class,
		const bmeNodeData& nodes,
		qint8 space_dim);

	float CalcElemAspectRatio(uint* nodePairs, uint numEdges, const int* conn,
		const bmeNodeData& nodes, qint8 space_dim,
		float& maxLen2, float& minLen2) const;

	uint GetEdgeNodePairs(const bmeElementClass* eClass,
		uint* nodePairs) const;

	// 
	// Methods to update the the angular deviation from optimal of an element
	// 

	void UpdateAngularDeviation(const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateAngularDeviation(const bmeElementClass** elem_classes,
		const uint num_elem_class,
		const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateAngularDeviation(const int* connectivity,
		const uint num_elem,
		const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateAngularDeviation(const int* connectivity,
		const bmeNodeData& nodes,
		const uint element_index,
		qint8 space_dim);

	void UpdateAngularDeviation(const bmeElementClass* this_class,
		const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateAngularDeviationQuads(const bmeElementClass* this_class,
		const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateAngularDeviationQuads2D(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateAngularDeviationQuads3D(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateAngularDeviationTris(const bmeElementClass* this_class,
		const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateAngularDeviationTris2D(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateAngularDeviationTris3D(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateAngularDeviationHexs(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateAngularDeviationPrisms(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateAngularDeviationTets(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateAngularDeviationQuad2D(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	void UpdateAngularDeviationQuad3D(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	void UpdateAngularDeviationTri2D(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	void UpdateAngularDeviationTri3D(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	void UpdateAngularDeviationHex(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	void UpdateAngularDeviationPrism(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	void UpdateAngularDeviationTet(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	//
	// methods to evaluate the angular deviation of a single element
	//
	float EvaluateAngularDeviationQuad(const int* connectivity,
		const bmeNodeData& nodes,
		qint8 space_dim);

	float EvaluateAngularDeviationQuad(const uint node_id,
		const int* connectivity,
		const bmeNodeData& nodes,
		qint8 space_dim);

	float EvaluateAngularDeviationTri(const int* connectivity,
		const bmeNodeData& nodes,
		qint8 space_dim);

	//
	//  Methods that compute the angular deviation of a single element
	//  
	float ComputeAngularDeviationQuad2D(const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationQuad3D(const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationTri2D(const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationTri3D(const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationQuad2D(const int* connectivity,
		const uint start_index,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationQuad3D(const int* connectivity,
		const uint start_index,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationTri2D(const int* connectivity,
		const uint start_index,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationTri3D(const int* connectivity,
		const uint start_index,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationHex(const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationPrism(const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationTet(const int* connectivity,
		const bmeNodeData& nodes);


	float ComputeAngularDeviationQuad2D(const uint node_id,
		const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationQuad3D(const uint node_id,
		const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationHex(const uint node_id,
		const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationPrism(const uint node_id,
		const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeAngularDeviationTet(const uint node_id,
		const int* connectivity,
		const bmeNodeData& nodes);

	// 
	// methods to update the shape factor of a given element
	// 
	void UpdateShapeFactor(const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateShapeFactor(const bmeElementClass** elem_classes,
		const uint num_elem_class,
		const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateShapeFactor(const bmeElementClass* this_class,
		const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateShapeFactorQuads(const bmeElementClass* this_class,
		const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateShapeFactorQuads2D(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateShapeFactorQuads3D(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateShapeFactorTris(const bmeElementClass* this_class,
		const bmeNodeData& nodes,
		qint8 space_dim);

	void UpdateShapeFactorTris2D(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateShapeFactorTris3D(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateShapeFactorHexs(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateShapeFactorPrisms(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateShapeFactorTets(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateShapeFactorQuad2D(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	void UpdateShapeFactorQuad3D(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	void UpdateShapeFactorTri2D(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	void UpdateShapeFactorTri3D(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	void UpdateShapeFactorHex(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	void UpdateShapeFactorPrism(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	void UpdateShapeFactorTet(const int* connectivity,
		const bmeNodeData& nodes,
		uint element_index);

	//
	//  Methods that compute the shape factor of a single element
	//  
	float ComputeShapeFactorQuad2D(const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeShapeFactorQuad3D(const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeShapeFactorTri2D(const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeShapeFactorTri3D(const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeShapeFactorHex(const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeShapeFactorPrism(const int* connectivity,
		const bmeNodeData& nodes);

	float ComputeShapeFactorTet(const int* connectivity,
		const bmeNodeData& nodes);

	// 
	// Methods to compute angular deviations at all nodes
	//
	void UpdateAngDevAtNodes(const bmeElementClass* this_class,
		const bmeNodeData& nodes);
	void UpdateAngDevAtNodesQuads(const bmeElementClass* this_class,
		const bmeNodeData& nodes);
	void UpdateAngDevAtNodesTris(const bmeElementClass* this_class,
		const bmeNodeData& nodes);

	void UpdateAngDevAtNodesQuad(const int* connectivity,
		const bmeNodeData& nodes,
		const uint element_index);
	void UpdateAngDevAtNodesTri(const int* connectivity,
		const bmeNodeData& nodes,
		const uint element_index);


	//
	// Methods for updating min and max face angles
	//
	void UpdateMinMaxAngles(const bmeNodeData& nodes);
	void UpdateMinMaxAngles(const bmeElementClass** elem_classes,
		const uint num_elem_class,
		const bmeNodeData& nodes);
	void UpdateMinMaxAngles(const bmeElementClass* this_class,
		const bmeNodeData& nodes);
	void FindMaskPosition(unsigned int mask, int& face, int& edge) const;

	// 
	// simple math utilities
	//

	// Find the largest angular deviation from optimum given the dot products
	// of the normalized vectors radiating from the nodes.
	float GetLargestAngularDeviationQuad(const float dp1,
		const float dp2,
		const float dp3,
		const float dp4);

	float GetLargestAngularDeviationTri(const float dp1,
		const float dp2,
		const float dp3);

	float GetLargestAngularDeviationAtNodeQuad(const float dp1,
		const float dp2,
		const float dp3,
		const float dp4);


	//   Get the square of a distance in 2D space
	float GetDistanceSQ2D(const bmeNodeData& nodes,
		uint ind1,
		uint ind2) const;
	float GetDistanceSQ3D(const bmeNodeData& nodes,
		uint ind1,
		uint ind2) const;
	// get angle between two vectors - in radians [0..PI]
	float GetAng3D(const float* v1,
		const float* v2);
	float GetAng2D(const float* v1,
		const float* v2);

	void GetNormalizedVector2D(const bmeNodeData& nodes,
		uint ind1,
		uint ind2,
		float* v);

	void GetNormalizedVector3D(const bmeNodeData& nodes,
		uint ind1,
		uint ind2,
		float* v);

	float ComputeSignedAreaTri(uint ind1,
		uint ind2,
		uint ind3,
		const bmeNodeData& nodes,
		bool space2D) const;

	double GetLargestAngDeviation(double* angels,
		double opt_ang,
		uint num_ang);

	double ComputeAngleAtNode(float vin[],
		float vout[],
		gslVector& normal);

	float GetCos(const float) const;

	//
	// Operator - not implemented
	//
	gmeMeshQualityEvaluator& operator=(const gmeMeshQualityEvaluator&);
	bool operator==(const gmeMeshQualityEvaluator&) const;
	bool operator!=(const gmeMeshQualityEvaluator&) const;
};

#endif  // #ifdef gmeMeshQualityEvaluator_h