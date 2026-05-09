#ifndef odiKModelShortcut_h
#define odiKModelShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <ddrModelContainer.h>

// Forward declarations
class odiKModel;
class odiKAssembly;

ddrSHORTCUT_DECL(odiKModel, odiKModelShortcut);
ddrDICTIONARY_SHORTCUT_DECL(ddrModelContainer, odiKModel, odiKModelInModelContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKAssembly, odiKModel, odiKModelInAssemblyShortcut);

#endif
