/* -*- mode: c++ -*- */
#ifndef skcTypes_h
#define skcTypes_h

//
// Begin local includes
#include <omuPrimEnum.h>
#include <sesCPickGC.h>

// primary types of sketch entities

enum skcIPRules
{
    skc_IP_RULE_PROJ = 0,
    skc_IP_RULE_INTR,
    skc_IP_RULE_MID,
    skc_IP_RULE_VERTEX,
    skc_IP_RULE_TANG,
    skc_IP_RULE_SELFX,
    skc_IP_RULE_PERPENDICULAR,
    skc_IP_RULE_POINTONCURVE,
    skc_IP_RULE_POINTONCURVEANDGRID
};

enum skcIPFlavor
{
    skc_IP_FLAVOR_VANILLA = 0,
    skc_IP_FLAVOR_CONTINUOUS,
    skc_IP_FLAVOR_PERP_AT_START,
    skc_IP_FLAVOR_HORIZONTAL,
    skc_IP_FLAVOR_VERTICAL
};


enum skcTransformOp
{
    skc_Translate = 0,
    skc_Rotate,
    skc_Scale,
    skc_Mirror
};

enum skcStatus
{
    skc_Underdefined = 0,
    skc_Overdefined,
    skc_Welldefined
};

enum skcSolutionType
{
    skc_Standard = 0,
    skc_Weighted,
    skc_MinimumMove,
    skc_Relaxation
};

enum skcConstraintType
{
    skc_COINCIDENT = 0,
    skc_CONCENTRIC,///< center , start, end defined       
    skc_TANGENT,
    skc_PARALLEL,
    skc_PERPENDICULAR,///< three points defined on the arc(start,mid, end)
    skc_FIXED,
    skc_EQUAL_DISTANCE,
    skc_HORIZONTAL,
    skc_VERTICAL,
    skc_NORMAL, ///< perpendicular with non-directed geom
    skc_SYMMETRY,
    skc_MIDPOINT,
    skc_EQUAL_RADIUS
};


#define skcWHITE    0
#define skcYELLOW   1
#define skcCYAN     2
#define skcMAGENTA  3
#define skcGREEN    4
#define skcBLUE     5
#define skcRED      7


typedef omuPrimEnum<skcStatus, 1> skcStatusConst;

#endif  // #ifdef skc_types_h