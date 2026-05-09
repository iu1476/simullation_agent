/* -*- mode: c++ -*- */
#ifndef gmlGMAdo_h
#define gmlGMAdo_h

// Begin local includes

#include <dbmPtrAdo.h>
#include <gmlGeometricModel.h>

/*todo
bio_Ifilter& operator>>(bio_Ifilter&, gml_GeometricModel*&);
bio_Ofilter& operator<<(bio_Ofilter&, const gml_GeometricModel*);

// necessary because of trep aliasing problems
bio_Ifilter& operator>>(bio_Ifilter&, gml_GeometricModel&);
bio_Ofilter& operator<<(bio_Ofilter&, const gml_GeometricModel&);
*/
DBMPTRADO_DECL(gmlGeometricModel, gmlGMAdo);

#endif
