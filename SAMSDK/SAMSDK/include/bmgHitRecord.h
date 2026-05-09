/* -*- mode: c++ -*- */
#ifndef bmgHitRecord_h
#define bmgHitRecord_h

// Begin local includes
#include <bmeTypes.h>
#include <g3dPoint.h>
#include <gdyHitRecord.h>
#include <gruDirectionArrow.h>

class bmeMesh;
class gslMatrix;
/* todo
class bio_Ofilter;
class bio_Ifilter;
class pnt_PrettyPrint;
*/
class gdyDisplayRep;
class gdyCompositeHitCTX;

// End local includes


class bmgHitRecord : public gdyHitRecord
{
public:

    // Constructor
    bmgHitRecord(bmeCType type, uint instId, uint id,
        gdySurfType = gdy_INVALID_SURF);
    bmgHitRecord(bmeCType type, uint instId, uint id,
        float depth, gdySurfType = gdy_INVALID_SURF,
        float featureAngle = -1.0);

    bmgHitRecord(const gdyCompositeHitCTX& ctx, uint id, float depth, const g3dPoint& sample = g3dPoint());
    bmgHitRecord(const bmgHitRecord&);
    bmgHitRecord& operator=(const bmgHitRecord&);

    bool operator==(const bmgHitRecord&) const;
    bool operator!=(const bmgHitRecord&) const;

    virtual bool IsEqual(const gdyHitRecord& other)const;
    virtual ~bmgHitRecord();

    // Access methods
    bmeCType Type() const { return type; }
    uint InstanceId() const { return instId; }
    uint Id() const { return id; }
    gdySurfType SurfType() const { return surfType; }
    float FeatureAngle() const { return featureAngle; }

    // Set method
    void SetSurfType(gdySurfType t) { surfType = t; }
    bool IsRefNode() const { return isRefNode; }
    void SetRefNode(bool tf) { isRefNode = tf; }

    // Arrow related methods
    enum bmeArrowPointType 
    {
        bme_STARTPOINT = 1000,
        bme_MIDPOINT,
        bme_ENDPOINT,
        bme_INVALIDPOINT
    };

    bool NeedsSideInfo(const bmeMesh* mesh) const;
    bool NeedsEndInfo(const bmeMesh* mesh) const;
    bool IsBeamHit(const bmeMesh* mesh) const;

    gruDirectionArrow CreateArrow(
        const gslMatrix& xform64,
        const bmeMesh* mesh,
        g3dListPoint& points,           // display points
        g3dListVector& vectors,          // requested arrow vector
        bool flip,
        double param = 0.5,
        bool along_tgt = false,
        bool reverse_sense = false,       // used only for edges
        bool input_points = false,        // used if pnts are calculated externally
        g3dPoint exPnt = g3dPoint()) const;

    void GetTangentsOn(
        const gdyDisplayRep& dispRep,        // display representation
        g3dListPoint& points,         // display points
        g3dListVector& tangents)const; // tangents at display points

    void GetNormalsOn(
        const gdyDisplayRep& dispRep,        // display representation
        g3dListPoint& points,         // display points
        g3dListVector& normals)const;  // tangents at display points
private:

    bmeCType type; // 32, 8
    uint instId; // 36, 9
    uint id; // 40, 10
    gdySurfType surfType; // 44, 11
    bool isRefNode; // 48

    float featureAngle; // 52, 13
};

#endif /* bmgHitRecord_h */