/*   -*- mode: c++ -*-   */
#ifndef odiKMeshContainer_h
#define odiKMeshContainer_h

// Begin local includes
#include <clsMap2Obj.h>
#include <cowArrayCOW.h>

class odiKMesh;

COWARRAYCOW2_DECL(odiKMesh, cowVirtual);
CLSMAP2OBJ_ITER_DECL(int, odiKMesh, odiKMeshContainer);

#endif /* odiKMeshContainer_h */
