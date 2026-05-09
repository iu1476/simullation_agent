/* -*- mode: c++ -*- */
#ifndef gmlListPoint_h
#define gmlListPoint_h

// Begin local includes

#include <omuObjVarray.h>
#include <gslPoint.h>
#include <caxEnum.h>

class gmlCoedgeGI;
class gmlFaceGI;
class gmlVertexGI;

class gmlInterestingPoint
{
public:
    gslPoint         point;                // interesting point coords
    int             id;                   // IP id
    caxIPRules       rule;                 // rule type code
    gslPoint         proj;                 // optional projection line pt
    const gmlVertexGI* vertex;         // optional vertex
    const gmlCoedgeGI* coedge;         // optional coedge
};


typedef omuObjVarray<gmlInterestingPoint>  gmlListPoint;

// The list of points is not pesrsistent, so don't instantiate
// the operators for them.

#endif  // #ifdef gmlListPoint_h
