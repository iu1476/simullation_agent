/*   -*- mode: c++ -*-   */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odiK_AssemblyContainer.h
//
// Description: Container for all assemblies within a Model
//

#ifndef odiKAssemblyContainer_h
#define odiKAssemblyContainer_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <clsMap2Obj.h>
#include <cowArrayCOW.h>

class odiKAssembly;
class QString;
COWARRAYCOW2_DECL(odiKAssembly, cowVirtual);
CLSMAP2OBJ_ITER_DECL(QString, odiKAssembly, odiKAssemblyContainer);

#endif /* odiKAssemblyContainer_h */