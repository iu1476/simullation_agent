/* -*- mode: c++ -*- */
#ifndef caxSweepOptions_h
#define caxSweepOptions_h

#include <caxConstants.h>
#include <caxStruct.h>
class transf;

///////////////////////////////////////////////////////////////////////
//
// sweep options - c.f. sg_husk/sweep/swp_spl.hxx
// the developer can collect all the desired sweep options into a single
// caxSweepOptions object and pass that as argument to api_SweepModel

class caxSweepOptions
{
    //    enum MiterType
    //    {
    //	default_miter,
    //	old_miter,
    //	new_miter,
    //	crimp_miter,
    //	bend_miter
    //    };

public:
    enum FeatureType  // info may be useful to lower functions
    {
        Unknown,
        Extrude,
        Revolve,
        Sweep,
        Hole,
        Loft
    };


public:

    FeatureType	 featureType;
    double		 draft_angle;
    double		 twist_angle;
    caxPoint* center_of_twist;
    void* to_face;

    bool		 isProfileRigid;
    caxPoint* startOfPath;

    caxSweepOptions(FeatureType ftype = Unknown);
    ~caxSweepOptions();

    void SetToFace(void* in_to_face) { to_face = in_to_face; }
    void SetDraftAngle(double ang) { draft_angle = ang; }
    void SetTwistAngle(double ang) { twist_angle = ang; }
    void SetCenterOfTwist(const caxPoint&);
    void SetProfileRigidityFlag(bool flag) { isProfileRigid = flag; }
    void SetStartOfPath(const caxPoint&);
    void SetFeatureType(FeatureType ftype) { featureType = ftype; }
};

#endif  // #ifdef caxSweepOptions_h