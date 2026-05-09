/* -*- mode: c++ -*- */
#ifndef mgtThicknessDataEvaluator_h
#define mgtThicknessDataEvaluator_h

//
// Includes
//


// Begin local includes

//#include <mem_AllocationOperators.h>

#include <omuVarrayInt.h>
#include <omiBlkBitVect.h>
#include <gmlListComponent.h>
#include <cowListInt.h>
#include <cowListDouble.h>

//
// Constants
//

//
// Forward declerations
//

class mshMesh;
class mshDiscreteFace;
class  mshDiscreteCoedge;
//class bmeNodeData;
//class bmeFEMNodeList;
class ElementNode;
class gmlFaceGI;
class gmlCoedgeGI;
class gslPoint;
class gslVector;

//class mgtThicknessDataEvaluator : public mem_AllocationOperators
class mgtThicknessDataEvaluator 
{
public:

    // Constructors, Destructor
    mgtThicknessDataEvaluator(bool use_high_accuracy = true);

    ~mgtThicknessDataEvaluator();
     
    bool ComputeThicknessAndOffset(const mshMesh* mesh,
				   const gmlFaceGI** faces,
				   const uint numfaces);

    bool GetNodalThickness(const gmlFaceGI** faces,
			   const uint num_faces,
			   cowListInt& node_ids,
			   cowListDouble& nodal_thickness) const;

    bool GetElemOffset(const gmlFaceGI** faces,
		       const uint num_faces,
		       cowListInt& elem_ids,
		       cowListDouble& elem_offset) const;

    const double* GetNodalTopThickness() const { return nodalTopThickness;} 
    const double* GetNodalBottomThickness() const { return nodalBottomThickness;} 
    const bool* HasNodalTopThickness() const {return hasNodalTopThickness;}
    const bool* HasNodalBottomThickness() const {return hasNodalBottomThickness;}

    // return copies of the arrays. Client should delete the arrays
    double* GetNodalTopThicknessNonConst() const;
    double* GetNodalBottomThicknessNonConst() const;

    const omiBlkBitVect& GetNodesWithInvalidNormal() const {return nodesWithInvalidNormals;}
protected:

private:

    const mshMesh* mesh;

    // At this level top and bottom refers to the side of the face.
    // top thickness is positive if it above the face normal, it may
    // also may be negative. 
    // Bottom thickness is negative if is is below the face normal, it may 
    // also be positive.
    // The top thickness has a larger or equal value than the bottom thickness
    // even if both are negative.
    // The total thickness is always positive.
    // Positive elem_offset indicate that the mid-surface is above the element
    double* nodalTopThickness;
    double* nodalBottomThickness;
    double* nodalThickness;
    double* elemOffset;
    bool* hasNodalTopThickness;
    bool* hasNodalBottomThickness;
    bool* hasElemOffset;


	gslVector* avgNodalNormals;
    gslVector* topBottomElemNormals;
    int* mapTBFaceToStartElem;

    // list of nodes that contain thickness specified directly (i.e. no projection)
    omiBlkBitVect nodesCnstThickness;

    omiBlkBitVect nodesAlongGeomEdges;

    // for each node stores the closest element id for the top and the bottom
    // Node is below the top faces and above the bottom faces. Below and above
    // are computed with resepct the avarage nodal normal
    int* closestTopElemId;
    int* closestBottomElemId;

    omiBlkBitVect nodesWithInvalidNormals;

    bool useHighAccuracy;

    void ClearAll();
    void InitializeData();

    bool ComputeThickness(const gmlFaceGI* target_face,
			  omiBlkBitVect& target_elems,
			  const int* map_face_to_de,
			  bool& has_top_node_without_thickness,
			  bool& has_bottom_node_without_thickness);

    void ComputeThickness(const mshDiscreteFace *df,
			  const gmlListComponent& ref_faces,
			  bool& has_top_node_without_thickness,
			  bool& has_bottom_node_without_thickness);

    void ComputeThickness(const mshDiscreteFace *df,
			  const gmlListComponent& top_faces,
			  const gmlListComponent& bottom_faces,
			  bool& has_top_node_without_thickness,
			  bool& has_bottom_node_without_thickness);

    bool ComputeThickness(const gmlFaceGI* src_face,
			  const uint node_id,
			  const gmlListComponent& ref_faces);

    bool ComputeThicknessGeomBased(const gmlFaceGI* target_face,
				   omiBlkBitVect& target_elems,
				   const int* map_face_to_de,
				   bool& has_top_node_without_thickness,
				   bool& has_bottom_node_without_thickness);

    void ComputeThicknessGeomBased(const mshDiscreteFace *df,
				   const gmlListComponent& ref_faces,
				   bool& has_top_node_without_thickness,
				   bool& has_bottom_node_without_thickness);

    bool ComputeThicknessGeomBased(const gmlFaceGI* src_face,
				   const uint node_id,
				   const gmlListComponent& ref_faces,
				   bool proj_to_face);

    void ComputeThicknessGeomBased(const mshDiscreteFace *df,
				   const gmlListComponent& top_faces,
				   const gmlListComponent& bottom_faces,
				   bool& has_top_node_without_thickness,
				   bool& has_bottom_node_without_thickness);

    bool ComputeThicknessBySurfProj(const gmlFaceGI* target_face,
				    const uint node_id);

    bool ComputeThicknessBySurfProj(const gmlFaceGI* target_face,
				    const uint node_id,
				    const gmlListComponent& top_faces,
				    const gmlListComponent& bottom_faces);

    void AssignThickness(const mshDiscreteFace *df,
			 const double thickness);
  
    bool GetDistance(const gmlFaceGI* src_face,
		     const gslPoint& src_pt,
		     const gmlListComponent& faces,
		     bool proj_to_face,
		     double& dist) const;

    void ComputeTotalNodalThickness();
    bool ComputeElemOffset(const omiBlkBitVect& target_elems);

    bool AssignThicknessToRemainingNodes(const gmlFaceGI** faces,
					 const uint num_faces,
					 int* map_face_to_de,
					 double* side_thickness,
					 bool* has_side_thickness);


/*    bool AssignThicknessToNodes(uint node_id,
				double* side_thickness,
				bool* has_side_thickness,
				ElementNode *elem_node,
				bmeFEMNodeList& ngbr_nodes,
				omuVarrayInt& target_node_stack,
				bool& has_node_without_thickness);
*/
    bool AssignThicknessToNodesWithInvalidNormals();

    void SetNodalThickness(const uint node_id,
			   double *nodal_thickness,
			   bool* has_nodal_thickness,
			   const double thickness);

    void ComputeAverageNodalNormal(const gmlFaceGI** faces,
				   const uint num_faces,
				   const int* map_face_to_de);

    void ComputeNodalNormal(const gmlFaceGI* faces,
			    const int* map_face_to_de,
			    gslVector*  face_avg_nodal_normals);

    void ComputeTopBottomMeshData(const gmlFaceGI** faces, 
				  const uint num_faces);

    void ReFacetGM(const gmlGeometricModel* gm, 
		   int target_granularity) const;
  
    void AddGCsToList(gmlListComponent& to_list,
		      gmlListComponent& from_list,
		      omiBlkBitVect& in_list) const;

    void GetTopBottomFaces(const gmlFaceGI**faces, 
			   const uint num_faces,
			   gmlListComponent& top_bottom_faces) const;

    bool GetDirectionalDistance(const uint node_id,
				const gmlListComponent& faces,
				const gmlFaceGI* initial_quess_face,
				const gmlFaceGI*& res_face,
				bool apply_search_tol,
				const double search_tol2, 
				double& min_dist,
				bool& above_tri,
				int& closest_elem_id) const;

    bool GetDirectionalDistance(const uint node_id,
				const gmlGeometricModel* gm,
				const omiBlkBitVect& faces,
				const omiBlkBitVect& allowable_faces,
				const gmlFaceGI*& closest_face,
				bool has_value,
				bool apply_search_tol,
				const double search_tol2,
				gslPoint& closest_xpt,
				double& min_dist,
				double& min_dist_sqr,
				bool& above_tri,
				int& closest_elem_id,
				bool& found_within_range) const;

    bool GetDirectionalDistance(const gslPoint& pt,
				const gslVector& dir,
				const gmlFaceGI* face,
				bool apply_search_tol,
				const double search_tol2, 
				double& min_dist_sqr,
				gslPoint& intersection_pt,
				bool& above_tri,
				int& closest_elem_id,
				bool& found_within_range) const;

    bool GetDirectionalDistance(const gslPoint& pt,
				const gslVector& dir,
				const gmlFaceGI* face,
				const gslPoint& tri_pt1,
				const gslPoint& tri_pt2,
				const gslPoint& tri_pt3,
				const gslVector& tri_normal,
				gslPoint& intersection_pt,
				bool& above_tri,
				double& dist_sqr) const;

    bool IsPointInside(const gslPoint& pt,
		       const gslPoint& tri_pt1,
		       const gslPoint& tri_pt2,
		       const gslPoint& tri_pt3) const;

    void IdentifyInvalidThickness(const gmlFaceGI** faces,
				  const uint num_faces,
				  const int* map_face_to_de,
				  bool& has_top_node_without_thickness,
				  bool& has_bottom_node_without_thickness);

    void IdentifyInvalidThickness(const gmlFaceGI** faces,
				  const uint num_faces,
				  const int* map_face_to_de,
				  double* side_thickness,
				  bool* has_side_thickness,
				  omiBlkBitVect& invalid_nodes_thickness,
				  double* nodal_thickness_tol);

    void UnsetNodeThickness(omiBlkBitVect& invalid_nodes_thickness,
			    double* side_thickness,
			    double* opp_side_thickness,
			    bool* has_side_thickness,
			    bool* has_opp_side_thickness,
			    int* closest_side_elem_id,
			    int* closest_opp_side_elem_id,
			    bool& side_without_thickness,
			    bool& opp_side_without_thickness);

    bool UnsetNodeThickness(uint node_id,
			    double* side_thickness,
			    double* opp_side_thickness,
			    bool* has_side_thickness,
			    bool* has_opp_side_thickness,
			    int* closest_side_elem_id,
			    int* closest_opp_side_elem_id,
			    bool& side_without_thickness,
			    bool& opp_side_without_thickness);

    void SetEdgeBits(const gmlCoedgeGI* ce,
		     omiBlkBitVect& bit_ce) const;

    void SetDataAlongEdges(const gmlFaceGI** faces, 
			   const uint num_faces);


    void IdentifyNodesWithUnknownNormals(const gmlCoedgeGI* coedge,
					 const mshDiscreteCoedge* dce,
					 gmlListComponent& ngbr_faces);

    void MakeTopBottomConsistent() const;

    void SetEdgeNodes(const mshDiscreteCoedge* dce);

   /*bool GetThicknessSearchTolerance(const uint node_id,
				    bmeFEMNodeList& ngbr_nodes,
				    ElementNode* elem_node,
				    double& search_tol2) const;
	*/
    //
    // Operator - not implemented
    //

    mgtThicknessDataEvaluator(mgtThicknessDataEvaluator& orig);

    mgtThicknessDataEvaluator& operator=(const mgtThicknessDataEvaluator&);
    bool operator==(const mgtThicknessDataEvaluator&) const;
    bool operator!=(const mgtThicknessDataEvaluator&) const;
};


#endif  // #ifdef mgtThicknessDataEvaluator_h
