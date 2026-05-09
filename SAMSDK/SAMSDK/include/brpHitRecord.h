/* -*- mode: c++ -*- */
#ifndef brpHitRecord_h
#define brpHitRecord_h

// Begin local includes
#include <gdyHitRecord.h>
/* todo
#include <gru_DirectionArrow.h>
*/
#include <gslVector.h>
#include <gslMatrix.h>
#include <gdyCompositeHit.h>
#include <QString>

// End local includes


// Forward Declarations
class gdyDisplayRep;
class ftrEvaluatedRep;
class ftrFeatureList;
class gmlGeometricComponent;
class g3dPoint;
class g3dVector;
class gmlFaceGI;
class gmlCoedgeGI;
class gdyCompositeHit;

class brpHitRecord : public gdyHitRecord
{
public:
    enum brpCType
    {
        brp_Vertex = 1000,
        brp_Edge,
        brp_Face,
        brp_Cell,
        brp_Body,
        brp_AllBodies,
        brp_RefPt,
        brp_None
    };

    enum brpArrow_Dir
    {
        brp_Auto_Dir = 2000,
        brp_Coedge_Dir,
        brp_Curve_Dir
    };

    // Constructor, Destructor
    brpHitRecord(gdyCompositeHitCTX ctx, uint idx, float zvalue,
        const g3dPoint& pnt);

    brpHitRecord(brpCType type, uint instId, uint pid, uint id,
        gdySurfType = gdy_INVALID_SURF);
    brpHitRecord(brpCType type, uint instId, uint pid, uint id,
        float depth, gdySurfType = gdy_INVALID_SURF);
    brpHitRecord(brpCType type, uint instId, uint pid, uint id,
        float depth, const g3dPoint& sample,
        gdySurfType = gdy_INVALID_SURF);
    brpHitRecord(const gmlGeometricComponent* gc, uint instId,
        int surfType = gdy_INVALID_SURF);


    virtual ~brpHitRecord();

    // Operators
    brpHitRecord(const brpHitRecord&);
    brpHitRecord& operator=(const brpHitRecord&);
    bool operator==(const brpHitRecord&) const;
    bool operator!=(const brpHitRecord&) const;

    virtual bool IsEqual(const gdyHitRecord& other)const;

    // Access methods
    brpCType Type() const { return type; }
    uint InstanceId() const { return instId; }
    uint PID() const { return pid; }
    uint Id() const { return id; }

    QString Name() const;
    gdyCompositeHitCTX GetCompositeHitCTX(
        gdyCompositeType = gdy_SingleCompEnm) const;

    // Is Surface Hit (For Use by brpPDO only)
    bool IsSurfaceHit() const { return surfHit; }

    // supports exclusion of lower dimension geometry entities
    // e.g. exclude an edge of a selected face
    bool IsExcludedLowerDimEntity() const { return isExcludedLowerDimEntity; }
    void SetExcludedLowerDimEntity(bool tf) { isExcludedLowerDimEntity = tf; }

    bool IsReinforcement()const { return isReinforcement; }
    void SetReinforcement(bool tf) { isReinforcement = tf; }
    QString ReinforcementName() const { return reinfName; }
    void SetReinforcementName(QString name) { reinfName = name; }
    gdyReinfType ReinforcementType() const { return reinfType; }
    void SetReinforcementType(gdyReinfType type) { reinfType = type; }

    bool IsIgnoredGC()const { return isIgnoredGC; }
    void SetIsIgnoredGC(bool tf) { isIgnoredGC = tf; }

    // For surfaces
    gdySurfType SurfType() const { return surfType; }
    void SetSurfType(gdySurfType t) { surfType = t; surfHit = true; }

    bool NeedsSideInfo(const gdyDisplayRep* dispRep) const;
    bool NeedsEndInfo(const gdyDisplayRep* dispRep) const;
    bool IsBeamHit(const gdyDisplayRep*) const;
    bool IsInterior(const ftrFeatureList* flist) const;

    // Creates list of points on entity
    void GetPointsOn(
        const gdyDisplayRep& dispRep,	// display representation
        const ftrEvaluatedRep& evalRep,	// evaluated representation
        double		    spacing,	// spacing between display points
        int 		    minDensity,	// minimum density of display points
        g3dListPoint& points,	// display points
        bool getInterior = false);	// T/F=face interior/surrounding edges

    void GetNormalsOn(
        const gdyDisplayRep& dispRep,	// display representation
        const ftrEvaluatedRep& evalRep,	// evaluated representation
        double		    spacing,	// spacing between display points
        int 		    minDensity,	// minimum density of display points
        g3dListPoint& points,	// display points
        g3dListVector& normals,	// normals at display points
        bool getInterior = true);	// T/F=face interior/surrounding edges

    void GetTangentsOn(
        const gdyDisplayRep& dispRep,	// display representation
        const ftrEvaluatedRep& evalRep,	// evaluated representation
        double		    spacing,	// spacing between display points
        int 		    minDensity,	// minimum density of display points
        g3dListPoint& points,	// display points
        g3dListVector& tangents,
        bool flip_tangent = false);     // true if to reverse the tangent dir.
    // Creates and returns the arrow. Does not display it.

    /* todo

    gruDirectionArrow CreateArrow(
        const ftrEvaluatedRep* evalRep,
        bool flip,
        double param = 0.5, // used only for edges
        bool along_tgt = false,  // used only for edges
        bool reverse_sense = false,// used only for edges
        brpArrow_Dir arrowDir = brpCurve_Dir) const;
    //bool use_coedge_dir = false) const;
    */

private:

    // utility for CreateArrow
    gslVector EdgeVector(
        const gmlCoedgeGI& coedge,
        double curve_param,
        bool tangent,
        bool reverse_sense,
        // only used if tangent = false
        gslVector plane_normal,
        bool normalToFace,
        brpArrow_Dir arrowDir = brp_Curve_Dir) const;
    //bool use_coedge_dir = false ) const;

    // utility for CreateArrow
    void EdgeVectors(
        const gmlCoedgeGI& edgeGI,
        const gmlFaceGI* faceGI, // pointer so it can be null
        double  spacing,	// spacing between display points
        int    minDensity,	// minimum density of display points
        bool reverseNormals,
        gslMatrix  matrix,
        g3dListPoint& points,	// display points
        g3dListVector& normals,	// normals at display points
        bool tangent, // true for tangent, false for normal,
        bool normalToFace
    ) const;
    brpCType type;
    uint instId;
    uint pid;
    uint id;
    gdySurfType surfType;
    bool surfHit; // is this surface hit? needed for special treatment of 
                  // anslytical rigid surfaces.

    // reinforcement hit context
    bool isReinforcement;
    QString reinfName;
    gdyReinfType reinfType;

    // isIgnoredGC hit context
    bool isIgnoredGC;

    bool isExcludedLowerDimEntity;
};


#endif /* brpHitRecord_h */