/* -*- mode: c++ -*- */
#ifndef gmlIFace_h
#define gmlIFace_h


//
// Begin Local Includes
//
#include <gmlBaseIGC.h>
#include <cowList.h>

//
//
// Forward Declarations
//
class gmlFaceGI;
//
// Class definition
//
typedef gmlBaseIGC<gmlFaceGI> gmlIFace;

COWLIST_DECL(gmlIFace, gmlListIFace);

#endif  // #ifdef gml_IFace_h