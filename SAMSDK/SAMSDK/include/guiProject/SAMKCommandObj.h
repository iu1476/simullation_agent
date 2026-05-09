/* -*- mode: c++ -*- */
#ifndef SAMKCommandObj_h
#define SAMKCommandObj_h

//
// Includes
//
// Begin local includes 
#include <gmeSymConst.h>
#include <gmeTypes.h>
#include <cowListString.h>
#include <omuSymConst.h>
#include <omuPrimTuple.h>
#include <SAMMeshEditEnum.h>
/* todo
#include <edtKRenumLocalProc.h>
*/
//
// Forward Declarations
//
class gdyDisplayRep;
class gdyCompositeHitSet;
class gdyHitRecord;
class bmgHitRecord;
class gcuGeomCommandObj;
class omuArguments;
class gslPoint;
class ftrPrimaryObject;
class ftrEvaluatedRep;


//
// Class definition
//

class SAMKCommandObj
{

public:
    // Constructors
    // Create a command object using base name, part name is needed only if the 
    // bas type is part since we can have more than one part in the model.
    SAMKCommandObj();

    ~SAMKCommandObj();

    // Methods
    // Mesh editing  Methods
    void CreateNode(const gdyHitRecord* local_csys_hit,
        double, double, double);

	void CreateNode(const QString& cmd,
		const double& x,
		const double& y,
		const double& z,
		const bool& mergeDuplicateNodes
		);

	void TranslateNode(const QString& tmpObjString,
		const QString& NodeSelString,
		QString& modeType,
		QString& distance,
		int& numberOfTimes
	);
	
    void DeleteNode(const QString& tmpObjString,
        const QString& nodeSelString,
        omuOnOffConst flag);

	void DeleteNodes(const QString& cmd,
		const QString& nodelabels);
	
	void DeleteNodes(const QString& cmd,
		const omuPrimTuple& nodes);

    void DeleteElement(const QString& tmpObjString,
        const QString& elemSelString,
        omuOnOffConst flag);

    void RefineElement(const QString& tempObjString,
        const QString& selString,
        double meshSize
    );

    void CollapseEdge(const gdyHitRecord* edge_hit, bool average_nodes, bool flip_collapse_direction);

    void SplitEdge(const gdyHitRecord* edge_hit, int split_method, double split_param);

    void SwapDiagonal(const gdyHitRecord* edge_hit);

    void SplitQuad(const gdyCompositeHitSet* elem_hits);

    void MergeTris(const gdyHitRecord* elem1_hit, const gdyHitRecord* elem2_hit);

    void EditNode(const QString& tmpObjString,
        const QString& nodeSelString,
        const gdyHitRecord* local_csys_hit,
        const gslPoint& xyz,
        bool offsetFlag,
        int unchanged_code,
        bool project_to_geom);

	void EditNode(const QString& cmd,
		const int& nodelabel,
		const double& x,
		const double& y,
		const double& z);

	void CreateMoveNode(const int* selections,int instance_id);

	void CreateMidNode(const int* selections,int instance_id);

	void CreateCutShell(const int* selections, int instance_id);

    void ProjectNode(const QString& tmpObjString,
        const QString& nodeSelString,
        const gdyHitRecord*);

    void AdjustMidSideNode(const QString& tmpObjString,
        const QString& nodeSelString,
        const double param);

    void CreateElement(gmeElementTypeValues element_type,
        const int* selections,
        int number_of_nodes,
        int instance_id,
		bool intersectNodes);

	void CreateElement(QString& elementType,
		QString& nodeLabels,
		int& elementLabel,
		int& intersectNodes,
		double& intersectTolerance
	);

	void CornerBracket(CornerBracketTypeEnum type,
		const int* selections,
		int number_of_nodes,
		int instance_id,
		double radius,
		omuPrimTuple& CircleCenter,
		omuPrimTuple& positiveExtend,
		omuPrimTuple& twoArcsExtend,
		omuPrimTuple& parabolaExtend);

	void CreateCircle(const int* selections, 
		int instance_id, 
		int segments,
		bool merge,
		double tolerance
	);

	void OpeningMesh(const int* selections,
		int instance_id,
		OpeningMeshTypeEnum type,
		double radius,
		double heigth,
		double length,
		double meshSize,
		int edgeLayers,
		double meshRange
	);

	void CornerBracket(QString element_type,
		const int* selections,
		int number_of_nodes,
		int instance_id,
		double radius,
		double x1,
		double y1,
		double x2,
		double y2,
		QString coord
	);

	void CreatePolyline(const int* selections, int number_of_nodes, int instance_id);

	void RotateElement(const QString& tmpObjString,
		const QString& elemSelString,
		QString& modeType,
		QString& axis,
		double angle,
		int& numberOfTimes,
		QString merge,
		double tol
	);

	void TranslateElement(const QString& tmpObjString,
		const QString& elemSelString,
		QString& modeType,
		QString& distance,
		int& numberOfTimes,
		QString merge,
		double tol
	);

	void TranslateElement2(const QString& tmpObjString,
		const QString& elemSelString,
		QString& modeType,
		QString& distance,
		int& numberOfTimes
	);

	void MirrorElement(const QString& tmpObjString,
		const QString& elemSelString,
		bool isCoordinatePlane,
		QString& principalPlane,
		double& offset,
		omuPrimTuple& x1y1z1,
		omuPrimTuple& x2y2z2,
		omuPrimTuple& x3y3z3,
		QString merge,
		double tol
	);

    void MergeNodes(const QString& tmpObjString,
        const QString& nodeSelString,
        const double merging_tol,
        bool remove_duplicate_elements,
        bool keepHighLabels);

    void MergeNodes(const QString& tmpObjString,
        const int node1,
        const int node2,
        bool remove_duplicate_elements,
        bool keepHighLabels);

    void PreviewMergeNodes(const QString& tmpObjString,
        const QString& nodeSelString,
        const double merging_tol,
        bool remove_duplicate_elements,
        bool keepHighLabels);

    void OrientElements(const QString& tmpObjString,
        const QString& elemSelString,
        const bmgHitRecord* ref_hit);

    void GenerateOffsetMesh(const QString& tmpObjString,
        const QString& elemSelString,
        int num_layers,
        double total_thickness,
        bool apply_initial_offset,
        double initial_offset,
        gmeOffsetType,
        int offset_orient,
        bool share_nodes_with_base,
        bool delete_base_shell_elems,
        bool transfer_set_surfaces,
        bool const_thickness_corners
    );

    void WrapMesh(const QString& tmpObjString, double radius);

    /* todo
    // local renumbering
    void RenumberNodesOrElements(edtKRenumLocalProc::entityEnm entity,
        edtKRenumLocalProc::methodEnm method,
        cowListInt* entityIds, int instId,
        int start, int increment, int offset);
    void RenumberNodesOrElements(edtKRenumLocalProc::entityEnm entity,
        edtKRenumLocalProc::methodEnm method,
        const QString& tmpObjString,
        const QString& selString,
        int start, int increment, int offset);
    void RenumberNodesOrElements(edtKRenumLocalProc::entityEnm entity,
        edtKRenumLocalProc::methodEnm method,
        int start, int increment, int offset);
        */

private:
    // Copy constructor with no definition
    SAMKCommandObj(const SAMKCommandObj&);

    // Operators
    SAMKCommandObj& operator=(const SAMKCommandObj&);
    bool operator==(const SAMKCommandObj&) const;
    bool operator!=(const SAMKCommandObj&) const;

    // Member functions

private:

    gcuGeomCommandObj* clientCmdObj;  // 0, 0

    const gdyDisplayRep* displayRep; // 8, 1
    const ftrPrimaryObject* primObj; // 16, 2
    const ftrEvaluatedRep* evalRep; // 24, 3

    // Get the client command object
    bool GetClientCmdObj();
    // Initialize temp variables
    void InitTempVar();

    // Send the command 
    void SendCommand(const QString& cmdName, omuArguments& args) const;

};


#endif  // #ifdef SAMKCommandObj_h
