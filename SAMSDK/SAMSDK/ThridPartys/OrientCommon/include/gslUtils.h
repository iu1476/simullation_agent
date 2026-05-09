/* -*- mode: c++ -*- */
#ifndef gslUtils_h
#define gslUtils_h

//
// Includes
//

#include <math.h>


// Begin local includes

#include <omiSingleton.h>
#include <gslPoint.h>
#include <gslVector.h>
#include <utiCoord3D.h>


class aioistream;
class gslDot;
class gslPlane;
class gslStLine;
class gslMatrix;
class omuPrimTuple;

enum gslFacetingAccuracy
{
    gsl_ExtraCoarse = 0,
    gsl_Coarse,
    gsl_Medium,
    gsl_Fine,
    gsl_ExtraFine,
    gsl_FacetingAccuracyUnknown
};

#define EXTRA_COARSE	0
#define COARSE		1
#define MEDIUM		2
#define FINE		3
#define EXTRA_FINE	4	

extern bool gslRealEqual(double x1, double y1, double tol = 1E-8);
extern bool gslRealRelEqual(double x1, double y1, double tol = 1E-8);

extern bool gslRealArrEqual(int size, double* x1, double* y1,
    double tol = 1E-8);
extern bool gslRealArrRelEqual(int size, double* x1, double* y1,
    double tol = 1E-8);

extern bool gslRealEqualDig(double x, double y, int num_sig_digits);

extern double gslRoundFloat(double x, int num_sig_digits);

extern double gslPower(double x, int n);

extern void gslWaitForCR(aioistream& in);
extern void gslEatToEnd(aioistream& in);

class gslUtil : public omiSingleton<gslUtil>
{
    friend class aciUtil;
    friend class omiSingleton<gslUtil>;
    gslUtil();

    double _resabs;

    double _resabs_sq;

    double _resnor;

    double _rescrv;

    double _resfit;

    double _display_factors[5];

    double _session_start;

    void SetResabs(double in) { _resabs = in; _resabs_sq = in * in; }
    void SetResnor(double in) { _resnor = in; }
    void SetRescrv() { _rescrv = _resnor / _resabs; }
    void SetResfit(double in) { _resfit = in; }
public:

    // usage: gslUtil::Instance().LinTol()
    double LinTol() { return gslUtil::_resabs; }
    double LinTolSq() { return gslUtil::_resabs_sq; }
    double AngTol() { return gslUtil::_resnor; }
    double CrvTol() { return gslUtil::_rescrv; }
    double FitTol() { return gslUtil::_resfit; }
    double DisplayFactor(int granularity)
    {
        return _display_factors[granularity];
    }
    double SessionStart() const { return _session_start; }
    void SetOldDisplayFactor(bool old);
};


//
//      Check whether the 3 given (non-overlapping) points are colinear
//
bool gslThreePointsColinear(
    const gslDot* dot1,
    const gslDot* dot2,
    const gslDot* dot3);


//
//     Compute plane unit normal from 3 (non-overlapping) points.
//     Return FALSE if the points are colinear.
//
bool gslNormalToThreePoints(
    const gslPoint& p1,
    const gslPoint& p2,
    const gslPoint& p3,
    gslVector& dir);                 // returned unit normal

bool gslPointsAreCoincident(const gslDot*,
    const gslDot*);
bool gslLinesAreParallel(const gslStLine*,
    const gslStLine*);
bool gslLinesAreSkew(const gslStLine*,
    const gslStLine*);
bool gslPlanesAreParallel(const gslPlane*,
    const gslPlane*);
// Returns FALSE if there is no segment with direction dir that connects 
// two points, one on each triangle

bool gslTriTriMinDirectionalDist(const gslVector& dir,
    const gslPoint& p1,
    const gslPoint& p2,
    const gslPoint& p3,
    const gslPoint& q1,
    const gslPoint& q2,
    const gslPoint& q3,
    const bool both_sides[2],
    double tri_tol,
    gslPoint points[2],
    double& dist);
bool gslInPlaneSegSegMinDirectionalDist(const gslVector& direction,
    const gslPoint& pt1,
    const gslPoint& pt2,
    const gslPoint& qt1,
    const gslPoint& qt2,
    const bool both_sides[2],
    double discr_tol,
    gslPoint points[2],
    double& dist);

double gslTruncate(double num, int places);

gslPoint gslGetPoint(omuPrimTuple& tup, bool threeD = true);
gslVector gslGetVector(omuPrimTuple& tup, bool threeD = true);

void gslSolveLinearSystem(double c11, double c12, double c13,
    double c21, double c22, double c23,
    double c31, double c32, double c33,
    double d1, double d2, double d3,
    double& x, double& y, double& z);

void gslNormalizeEqn(double& A, double& B, double& C, double& D);

void gslComputeCircumCircle(const gslPoint& p1,
    const gslPoint& p2,
    const gslPoint& p3,
    gslPoint& center,
    gslVector& z_axis);

void
gslTranscribe3PointsIntoOriginAndAxes(bool isNodesOnCircle,
    const gslPoint& p1,
    const gslPoint& p2,
    const gslPoint& p3,
    gslPoint& _origin,
    gslVector& _x_axis,
    gslVector& _y_axis,
    gslVector& _z_axis);



//
// Perform depth-first search in a cyclic graph
// Implementation is based on the book: 
// "The Design and Analysis of Computer Algorithms", A. V Aho, 
// J. E. Hopcroft and J. F. Ullman
// 


void gslDepthFirstSearch(const bool* graph,    // the connectivity list of the graph
    const int size,     // number of vertices
    int* connectivity,  // array set indices indicating to where node belogs
    int& num_sets);     // number of connected sets found


// Get the square of the distance between two points
double gslGetDistSqr(const gslPoint& pt1,
    const gslPoint& pt2);

void gslMergePointsWithinAcisTol(const gslArrayPoint& iOrigPts,
    gslArrayPoint& oMergedPtArray);

double gslComputeAreaTri(double xyz1[3],
    double xyz2[3],
    double xyz3[3],
    bool space2D = false);
double gslComputeAreaTriByPts(const gslPoint& p1,
    const gslPoint& p2,
    const gslPoint& p3,
    bool space2D = false);
double gslComputeAreaTriByCoords(utiCoord3D coords1,
    utiCoord3D coords2,
    utiCoord3D coords3,
    bool space2D = false);
double gslComputeRadiusTri(double xyz1[3],
    double xyz2[3],
    double xyz3[3],
    double area);
double gslComputeShapeFactorTri(double xyz1[3],
    double xyz2[3],
    double xyz3[3],
    bool space2D = false);
double gslComputeShapeFactorTriByPnts(const gslPoint& p1,
    const gslPoint& p2,
    const gslPoint& p3,
    bool space2D = false);

double gslComputeShapeFactorTriByCoords(utiCoord3D coords1,
    utiCoord3D coords2,
    utiCoord3D coords3,
    bool space2D = false);

#endif