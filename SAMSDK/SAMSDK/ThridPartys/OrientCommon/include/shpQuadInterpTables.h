/*   -*- mode: c++ -*-   */
#ifndef shpQuadInterpTables_h
#define shpQuadInterpTables_h

// Begin local includes
#include <shpInterpolationTables.h>
// End local includes
class shpOptions;

class shpQuadInterpTables
{
public:
    /// Returns pointer to a table containing isoparametric
    //  integration point locations
    static const float * getIntPntLocTblPtr( const shpOptions &opts);

    static const float* getIntPntWghtLocTblPtr(const shpOptions& opts);

    /// Returns pointer to a table containing isoparametric
    //  nodal locations
    static const float * getNdLocTblPtr( const shpOptions &opts);

    /// Returns pointer to a table containing nodal shape functions
    static const funcPtr * getNdFuncPtrTblPtr( const shpOptions &opts);

    /// Returns pointer to a table containing shape function derivitives
    //  dim = 0, 1, 2 for dG, dH, or dR
    static const funcPtr * getdUdGHRFuncPtrTblPtr( const shpOptions &opts, int dim );

    // Returns pointer to a table containing integration point weights
    // to determine nodal values for extrapolation
    static const float * getNdWghtTblPtr( const shpOptions &opts );

    // Returns pointer to a table containing integration point weights
    // (extrapolation from face integration points to face nodes)
    static const float * getFacialNdWghtTblPtr( const shpOptions &opts,
						int faceIdx );

    // Returns pointer for the BodyOp function
    static bodyOpPtr getBodyOpPtr( const shpOptions &opts );
};

#endif