
#ifndef gmlCompType_h
#define gmlCompType_h
// Begin local includes
#include <omuPrimEnum.h>

enum gmlCompType
{
    gml_INVALID_COMP_TYPE = 0,
    gml_CELL_TYPE,
    gml_FACE_TYPE,
    gml_COEDGE_TYPE,
    gml_VERTEX_TYPE
};
typedef omuPrimEnum<gmlCompType, 1> gmlCompTypeConst;

#endif // #ifndef gml_CompType_h