/* -*- mode: c++ -*- */
#ifndef skeTypes_h
#define skeTypes_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//
// Begin local includes
#include <omuPrimEnum.h>
#include <gmlBaseSketch.h>

enum skeIPRules 
{
	IP_RULE_PROJ,
	IP_RULE_INTR,
	IP_RULE_MID,
	IP_RULE_VERTEX,
	IP_RULE_TANG,
	IP_RULE_SELFX,
	IP_RULE_PERPENDICULAR,
	IP_RULE_POINTONCURVE,
	IP_RULE_POINTONCURVEANDGRID
};

enum skeIPFlavor 
{
	IP_FLAVOR_VANILLA,
	IP_FLAVOR_CONTINUOUS,
	IP_FLAVOR_PERP_AT_START,
	IP_FLAVOR_HORIZONTAL,
	IP_FLAVOR_VERTICAL
};

#endif  // #ifdef ske_types_h