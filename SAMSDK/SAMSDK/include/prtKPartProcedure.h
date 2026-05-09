/* -*- mode: c++ -*- */
#ifndef prtKPartProcedure_h
#define prtKPartProcedure_h

//
// Begin Local Includes
//
#include <modCPickProcedure.h>
#include <ptoKPartRepository.h>

//
// Define min/max limits of part and sketch sizes. 
//
// External influences and constraints: 
//      1) The ske library works to a linear tolerance LINTOL of 1e-6,
//         i.e. any points lying within this distance are considered to be
//         coincident.  The angluar tolerance ANGTOL is 1e-5, i.e. two
//         vectors within this angle are considered to be parallel.
//
//      2) ACIS has a similar pair of working tolerances
//               resabs=1e-06
//               resnor=1e-10
//         The tolerance resabs determines if two positions in space are
//         equal. This tolerance defines the smallest distance between two
//         distinct points. The tolerance resnor checks a number for
//         equality with 0. This checks components of numbers being 0, for
//         determining if vectors are parallel or perpendicular, or for
//         checking for zero lengths. The ratio of resabs to resnor gives
//         the largest numbers that can be represented (1.0e4).
//
// Occasionaly, it would be useful for the user to have control over the
// tolerance settings in ske and aci but, at present, he doesn't. The
// numbers chosen below are somewhat empirical and somewhat dictated by
// the above constraints. A better study is needed of the range of sizes
// which we expect to better satisy our users.
//
// The upper limit was set to 1e6 but was changed Oct 2 1998 after we
// found that ACIS 4.2 has sweep tolerance problems with 1e6
// By the above argument PART_MAX_SPHERE_DIAM should be 1e4 but let's
// allow 1e5 for now

// the maximum diameter of a part-enclosing sphere (#def avoids static init)
#define PART_MAX_SPHERE_DIAM                1.0e5

// the maximum size of any length parameter on any part feature
static const double PART_MAX_LENGTH = PART_MAX_SPHERE_DIAM;

// the minimum size of any detail (i.e. parameter) on any part feature,
// e.g. a hole depth, a blend radius, a revolved angle
static const double PART_MIN_DETAIL = 1.0e-5;

// the maximum sheet size for a sketch
static const double PART_MAX_SHEET_SIZE = PART_MAX_SPHERE_DIAM;

// the minimum sheet size for a sketch, any smaller causes sketching problems
static const double PART_MIN_SHEET_SIZE = 1.0e-3;


//
// Forward Declarations
//
class ptoKPart;
//
// Class definition
//

class prtKPartProcedure : public modCPickProcedure
{
public:
    // Constructors, Destructor
    prtKPartProcedure();
    prtKPartProcedure(const modCModePreReq&);
    ~prtKPartProcedure();

    virtual bool CheckPreRequisites(QString& errorStr);

protected:

    // Interface to fetch the "current part". The current part is the one
    // which is associated with the current viewport.
    QString CurrentPartName();
    const ptoKPart* CurrentPart();
    // Get the part repository that contains all the parts for the current
    // model. The current model is on one associated with the viewport that
    // was current when the mode was installed.
    const ptoKPartRepository& PartRepository();
    // 
    bool IsBaseFeature();

private:
    bool ActionHandledByBaseClass();

};

#endif  // #ifdef prtKPartProcedure_h