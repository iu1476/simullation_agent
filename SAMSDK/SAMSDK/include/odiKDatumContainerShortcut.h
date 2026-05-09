/*   -*- mode: c++ -*-   */
#ifndef odiKDatumContainerShortcut_h
#define odiKDatumContainerShortcut_h
// Includes

// Begin local includes
#include <ddrShortcut.h>
#include <dtuDatumContainer.h>
#include <odiKModel.h>

// Forward declarations

ddrSHORTCUT_DECL(dtuDatumContainer, odiKDatumContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKModel, dtuDatumContainer, odiKDatumContainerInModelShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKMesh, dtuDatumContainer, odiKDatumContainerInMeshShortcut);

#endif