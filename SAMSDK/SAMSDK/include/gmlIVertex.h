/* -*- mode: c++ -*- */
#ifndef gmlIVertex_h
#define gmlIVertex_h


//
// Begin Local Includes
//
#include <gmlBaseIGC.h>
#include <gmlVertexGI.h>
#include <cowList.h>
//
// Forward Declarations
//

//
// Class definition
//
typedef gmlBaseIGC<gmlVertexGI> gmlIVertex;

COWLIST_DECL(gmlIVertex, gmlListIVertex);

#endif  // #ifdef gmlVertex_h
