/* -*- mode: c++ -*- */
#ifndef caxCoedgeMpTable_h
#define caxCoedgeMpTable_h

#ifdef InterfacePragma
#pragma interface
#endif

// Begin local includes
#include <caxStruct.h>
// End local includes

/**
 *Define a data struct for maintaining a relationship between
 *a cax coedge and a nodal parameter where the edge is
 *to be split during mid-point subdivision
*/

class caxCoedgeMpTable
{
public:
    caxENTITY cax_entity;
    double coed_mid_param;
    double normalised_mid_param;
    double radial_div_no;
    double partner_radial_div_no;
};

#endif  // #ifdef caxCoedgeMpTable_h