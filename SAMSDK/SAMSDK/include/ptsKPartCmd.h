/* -*- mode: c++ -*- */
#ifndef ptsKPartCmd_h
#define ptsKPartCmd_h

//
// Begin Local Includes
//
#include <QString>
#include <gcuGeomCommandObj.h>
#include <sktKSymConst.h>
#include <omuVarrayPtr.h>
#include <ptsKSymConst.h>
#include <ftrFeatureType.h>
// #include <skc_Sketch.h>
#include <skcKSymConst.h>

//
// Forward Declarations
//
class gslPoint;
class gslVector;
class gslPlane;
class skeSketch;
class gdyHitRecord;
class gmlCoedgeGI;
class pslPickStep;
class omuPrimTuple;
class ptoKPart;
class gdyCompositeHitSet;

//
// Class definition
//
class ptsKPartCmd : public gcuGeomCommandObj
{
public:
	// Constructors, Destructor
	ptsKPartCmd();
	ptsKPartCmd(const QString& partName); // name in the repository.
	~ptsKPartCmd();

	////////////////////////////////////
	// Create a part

	void CreatePart(
		const QString& name,
		int dtype,
		int atype,
		bool twistDof);

	////////////////////////////////////
	// Housework
	void SetPartName(const QString& pName) { partName = pName; }
	void SetPrimaryObject(const QString& partName);

	void Project(const QString& sketch_name, const gslPlane& sketching_plane);

	QString MakeTransform(
		pslPickStep* plane,   // dashit! someone forgot a const
		bool                  flipped,
		pslPickStep* up,
		skcKOrientationEnm    orientation,
		const gslPoint& origin);

	virtual QString GetPrimObjString() const;
	QString GetVarName() { return partVarName; };

	////////////////////////////////////
	// Base features

	void BaseSolidExtrude(
		const QString& sketch_name,
		double         depth,
		bool           hasTwist,
		double          pitch,
		bool            hasDraft,
		double          draftAngle);

	void BaseShellExtrude(
		const QString& sketch_name,
		double         depth,
		bool           hasTwist,
		double          pitch,
		bool            hasDraft,
		double          draftAngle);

	void BaseSolidRevolve(
		const QString& sketch_name,
		double         angle,
		bool            revolve_dir,
		bool            hasPitch,
		double         pitch,
		bool           pitch_dir,
		bool           coil_like);

	void BaseShellRevolve(
		const QString& sketch_name,
		double         angle,
		bool           revolve_dir,
		bool           hasPitch,
		double        pitch,
		bool           pitch_dir,
		bool           coil_like);

	void BaseShell(
		const QString& sketch_name);

	void BaseWire(
		const QString& sketch_name);

	void BaseSolidSweep(
		const QString& section_sketch_name,
		const QString& path_sketch_name);

	void BaseShellSweep(
		const QString& section_sketch_name,
		const QString& path_sketch_name);

	void AnalyticRigidSurfExtrude(
		const QString& sketch_name,
		double         depth = 0.0);

	void AnalyticRigidSurfRevolve(
		const QString& sketch_name);

	void AnalyticRigidSurf2DPlanar(
		const QString& sketch_name);

	////////////////////////////////////
	// Non-Base features

	void SolidExtrudeBlind(
		pslPickStep* plane,   // dashit! someone forgot a const
		bool                  flipped,
		pslPickStep* edge,
		skcKOrientationEnm   orientation,
		const QString& sketch_name,
		double                depth,
		bool                  hasTwist,
		double                pitch,
		bool                  hasDraft,
		double                draftAngle,
		bool                  extrudeDirSwitch,
		bool                  keepIntBoundaries);

	void SolidExtrudeUpto(
		pslPickStep* plane,
		bool                  flipped,
		pslPickStep* edge,
		skcKOrientationEnm   orientation,
		const QString& sketch_name,
		const brpHitRecord* to_face,
		bool                  hasTwist,
		double                pitch,
		bool                  hasDraft,
		double                draftAngle,
		bool                  extrudeDirSwitch,
		bool                  keepIntBoundaries);

	void ShellExtrudeBlind(
		pslPickStep* plane,
		bool                  flipped,
		pslPickStep* edge,
		skcKOrientationEnm   orientation,
		const QString& sketch_name,
		double                depth,
		bool                  hasTwist,
		double                pitch,
		bool                  hasDraft,
		double                draftAngle,
		bool                  extrudeDirSwitch,
		bool                  keepInternalBoundaries);

	void ShellExtrudeUpto(
		pslPickStep* plane,
		bool                  flipped,
		pslPickStep* edge,
		skcKOrientationEnm   orientation,
		const QString& sketch_name,
		const brpHitRecord* to_face,
		bool                  hasTwist,
		double                pitch,
		bool                  hasDraft,
		double                draftAngle,
		bool                  extrudeDirSwitch,
		bool                  keepInternalBoundaries);

	void Shell(
		pslPickStep* plane,
		bool                  flipped,
		pslPickStep* edge,
		skcKOrientationEnm   orientation,
		const QString& sketch_name);

	void Wire(
		pslPickStep* plane,
		bool                  flipped,
		pslPickStep* edge,
		skcKOrientationEnm   orientation,
		const QString& sketch_name);

	void SolidRevolve(
		pslPickStep* plane,   // dashit! someone forgot a const
		bool                  flipped,
		pslPickStep* edge,
		skcKOrientationEnm   orientation,
		const QString& sketch_name,
		double                angle,
		bool                  revolve_dir,
		bool                  hasPitch,
		double                 pitch,
		bool                  pitch_dir,
		bool                  coil_like,
		bool                  keepIntBoundaries);

	void ShellRevolve(
		pslPickStep* plane,
		bool                  flipped,
		pslPickStep* edge,
		skcKOrientationEnm   orientation,
		const QString& sketch_name,
		double                angle,
		bool                  revolve_dir,
		bool                  hasPitch,
		double                pitch,
		bool                  pitch_dir,
		bool                  coil_like,
		bool                  keepInternalBoundaries);

	void SolidSweep(
		pslPickStep* path_plane,
		pslPickStep* path_up,
		skcKOrientationEnm   orientation_path,
		const QString& path_sketch_name,
		pslPickStep* prof_up,
		skcKOrientationEnm   orientation_prof,
		const QString& prof_sketch_name,
		bool                  keepIntBoundaries);

	void SolidSweep2(
		pslPickStep* path_plane,
		pslPickStep* path_up,
		skcKOrientationEnm   orientation_path,
		const QString& path_sketch_name,
		pslPickStep* path_edges,
		pslPickStep* profile_plane,
		pslPickStep* prof_up,
		skcKOrientationEnm   orientation_prof,
		const QString& prof_sketch_name,
		pslPickStep* profile_face,
		bool                  hasTwist,
		double                pitch,
		bool                  hasDraft,
		double                draftAngle,
		bool                  switchSweepDir,
		bool                  isProfileRigid,
		bool                  keepIntBoundaries);

	void ShellSweep(
		pslPickStep* path_plane,
		pslPickStep* path_up,
		skcKOrientationEnm   orientation_path,
		const QString& path_sketch_name,
		pslPickStep* prof_up,
		skcKOrientationEnm   orientation_prof,
		const QString& prof_sketch_name,
		bool                  keepInternalBoundaries);

	void ShellSweep2(
		pslPickStep* path_plane,
		pslPickStep* path_up,
		skcKOrientationEnm   orientation_path,
		const QString& path_sketch_name,
		pslPickStep* path_edges,
		pslPickStep* profile_plane,
		pslPickStep* prof_up,
		skcKOrientationEnm   orientation_prof,
		const QString& prof_sketch_name,
		pslPickStep* profile_edges,
		bool                  hasTwist,
		double                pitch,
		bool                  hasDraft,
		double                draftAngle,
		bool                  switchSweepDir,
		bool                  isProfileRigid,
		bool                  keepIntBoundaries);

	void CutSweep(
		pslPickStep* path_plane,
		pslPickStep* path_up,
		skcKOrientationEnm   orientation_path,
		const QString& path_sketch_name,
		pslPickStep* prof_up,
		skcKOrientationEnm   orientation_prof,
		const QString& prof_sketch_name);

	void CutSweep2(
		pslPickStep* path_plane,
		pslPickStep* path_up,
		skcKOrientationEnm   orientation_path,
		const QString& path_sketch_name,
		pslPickStep* path_edges,
		pslPickStep* profile_plane,
		pslPickStep* prof_up,
		skcKOrientationEnm   orientation_prof,
		const QString& prof_sketch_name,
		pslPickStep* profile_face,
		bool                  hasTwist,
		double                pitch,
		bool                  hasDraft,
		double                draftAngle,
		bool                  switchSweepDir,
		bool                  isProfileRigid);

	void CutExtrudeBlind(
		pslPickStep* plane,
		bool                  flipped,
		pslPickStep* edge,
		skcKOrientationEnm   orientation,
		const QString& sketch_name,
		double                depth,
		bool                  hasTwist,
		double                pitch,
		bool                  hasDraft,
		double                draftAngle,
		bool                  extrudeDirSwitch);

	void CutExtrudeThruAll(
		pslPickStep* plane,
		bool                  flipped,
		pslPickStep* edge,
		skcKOrientationEnm   orientation,
		const QString& sketch_name,
		bool                  hasTwist,
		double                pitch,
		bool                  hasDraft,
		double                draftAngle,
		bool                  extrudeDirSwitch);

	void CutExtrudeUpto(
		pslPickStep* plane,
		bool                  flipped,
		pslPickStep* edge,
		skcKOrientationEnm   orientation,
		const QString& sketch_name,
		const brpHitRecord* to_face,
		bool                  hasTwist,
		double                pitch,
		bool                  hasDraft,
		double                draftAngle,
		bool                  extrudeDirSwitch);

	void CutRevolve(
		pslPickStep* plane,
		bool                  flipped,
		pslPickStep* edge,
		skcKOrientationEnm   orientation,
		const QString& sketch_name,
		double                angle,
		bool                  revolve_dir,
		bool                  hasPitch,
		double                pitch,
		bool                  pitch_dir,
		bool                  coil_like);

	void Cut(const QString& sketch_name);

	void Loft(
		ftrFeatureType mode,
		omuVarrayPtr& sec_comp_hits,
		omuVarrayPtr& path_comp_hits,
		bool virtualGuides,
		prtFTangencyEnm startcond,
		double start_angle,
		double start_mag,
		prtFTangencyEnm endcond,
		double end_angle,
		double end_mag,
		bool keepInternalBoundaries);



	void Wire2pts(pslPickStep* p1, pslPickStep* p2);

	void WireThroughPoints(ftrFeatureType modeType,
		const gslArrayPoint& pts,
		omuVarrayPtr& hits,
		bool smooth_closed_spline, ///< applicable only for closed splines
		bool merge_wire = true,
		bool boolean = true
	);

	void FilletVertices(int num_verts, const brpHitRecord** verts,
		double radius);


	void Round(
		int                 nmr_edges,
		const brpHitRecord** edges,
		double                radius);

	void Chamfer(
		int                 nmr_edges,
		const brpHitRecord** edges,
		double                length);

	void RemoveFacesAndStitch(
		int                 nmr_faces,
		const brpHitRecord** faces);

	void CopyCompressFeatureList(
		QString& old_name,
		QString& new_name);

	void HoleBlind(
		pslPickStep* plane,
		bool                  flipped,
		double                diameter,
		const brpHitRecord* edge1,
		double                d1,
		const brpHitRecord* edge2,
		double                d2,
		double                depth);

	void HoleThruAll(
		pslPickStep* plane,
		bool                  flipped,
		double                diameter,
		const brpHitRecord* edge1,
		double                d1,
		const brpHitRecord* edge2,
		double                d2);

	void Hole(
		double                diameter,
		const brpHitRecord* edge1,
		double                d1,
		const brpHitRecord* edge2,
		double                d2);

	void CheckGeometry(
		int = 0,
		int = 0,
		int = 0);

	void RigidBodyPoint(const gdyHitRecord* pointRec);

	void RigidBodyPoint(double x, double y, double z);

	void AssignSection(
		int nmr_regions,
		const brpHitRecord** regions,
		const QString& section_name,
		const double ffset
	);
	void AssignSection(
		const QString& region_str,
		const QString& section_name,
		const double offset
	);

	void Shell(const QString& sketch_name);

	void Wire(const QString& sketch_name);

	void QueryAttributes();
	void QueryVolume();

	void SetAccuracy(double acc) 
	{
		accuracy = acc;
	}

	double GetAccuracy() { return accuracy; }

	void SetSelfIntersectionChecks(bool value);

	void RefineMesh();

	void InitTempVars();
	void ResetPartName();

protected:
	QString partVarName;  // 608, 76; 616, 77 Variable name of the part
	QString partName;     // 624, 78; 632, 79 name in the repository of the part
	double accuracy;      // 640, 80 Be able to pass down a user accuracy when needed

private:
	const gdyDisplayRep* ConstDisplayRep() const;
	const ftrEvaluatedRep& ConstEvaluatedRep() const;

};

#endif  // #ifdef ptsKPartCmd_h