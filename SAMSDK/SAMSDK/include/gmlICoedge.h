/* -*- mode: c++ -*- */
#ifndef gmlICoedge_h
#define gmlICoedge_h


//
// Begin Local Includes
//
#include <gmlBaseIGC.h>
#include <gmlCoedgeGI.h>
#include <cowList.h>
//
//
// Forward Declarations
//

//
// Class definition
//
typedef gmlBaseIGC<gmlCoedgeGI> gmlICoedge;

COWLIST_DECL(gmlICoedge, gmlListICoedge);

#endif  // #ifdef gmlICoedge_h


