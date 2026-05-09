/* -*- mode: c++ -*- */
#ifndef gmlICell_h
#define gmlICell_h


//
// Begin Local Includes
//
#include <gmlBaseIGC.h>
#include <gmlCellGI.h>
#include <cowList.h>
//
//
// Forward Declarations
//

//
// Class definition
//
typedef gmlBaseIGC<gmlCellGI> gmlICell;

COWLIST_DECL(gmlICell, gmlListICell);

#endif  // #ifdef gmlICell_h
