/* -*- mode: c++ -*- */
#ifndef mrfKUtils_h
#define mrfKUtils_h

// Includes

// Begin local includes
#include <shpTypes.h>
#include <mrfKSymConst.h>

// Forward Declarations
class bmeMesh;
class btrMesh;
class omeMesh;
class mgtMeshPart;
class ftrPrimaryObject;
class omuPrimitive;
class omuArguments;


// Function Declaration
omuPrimitive* mrfKGenerateMesh(ftrPrimaryObject* po, omuArguments& args);
omuPrimitive* mrfKGenerateMesh( ftrPrimaryObject *po, mrfKElemShapeConst& elemType );
omeMesh* mrfKTetMesh( const mgtMeshPart &part );

int mrfKGlobalElementOrder( const bmeMesh* );
bool mrfKSameOrderTri( const bmeMesh* );
bool mrfKAllPlanar( const bmeMesh* );
bool mrfKIsLinearTriMesh( const bmeMesh * );
bool mrfKIsSameOrderTriMesh( const bmeMesh * );

btrMesh* mrfKCreateTriMesh( const bmeMesh* );

omeMesh* mrfKShellFromSolidMesh( const mgtMeshPart &part );

#endif  // #ifdef mrfK_Utils_h
