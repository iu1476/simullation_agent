/*   -*- mode: c++ -*-   */
#ifndef shpInterpolationTables_h
#define shpInterpolationTables_h

// Begin local includes
// End local includes

class shpOptions;
class utiCoordCont3D;
typedef float (*funcPtr)(float, float, float);
typedef void (*bodyOpPtr)(const utiCoordCont3D&, float*);


class shpInterpolationTables
{
public:
    /// Returns pointer to a table containing isoparametric
    //  integration point locations
    static const float* getIntPntLocTblPtr(const shpOptions& opts);

    /// Returns pointer to a table containing isoparametric
    //  nodal locations
    static const float* getNdLocTblPtr(const shpOptions& opts);

    /// Returns pointer to a table containing isoparametric
    //  centroid locations
    static const float* getCenterLocTblPtr(const shpOptions& opts);

    /// Returns pointer to a table containing nodal shape functions
    static const funcPtr* getNdFuncPtrTblPtr(const shpOptions& opts);

    /// Returns pointer to a table containing shape function derivitives
    //  dim = 0, 1, 2 for dG, dH, or dR
    static const funcPtr* getdUdGHRFuncPtrTblPtr(const shpOptions& opts, int dim);


    // Returns pointer to a table containing integration point weights
    // to determine nodal values for extrapolation
    static const float* getNdWghtTblPtr(const shpOptions& opts);

    // Returns pointer to a table containing integration point weights
    // (extrapolation from face integra-tion points to face nodes) 
    static const float* getFacialNdWghtTblPtr(const shpOptions& opts,
        int faceId);

    // Returns pointer to a table containing integration point weights
    // to determine face values for quilt extrapolation
    static const float* getFcWghtTblPtr(const shpOptions& opts);

    // Returns pointer to a table containing isoparametric locations
    // of face centroids
    static const float* getFcCenterLocTblPtr(const shpOptions& opts);

    // Returns pointer for the BodyOp function
    static bodyOpPtr getBodyOpPtr(const shpOptions& opts);
};

#endif