/*   -*- mode: c++ -*-   */
#ifndef odiKDatumShortcut_h
#define odiKDatumShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <dtuDatumContainer.h>
#include <dtuDatum.h>

// Forward declarations

ddrSHORTCUT_DECL(dtuDatum, odiKDatumShortcut);
ddrDICTIONARY_SHORTCUT_DECL(dtuDatumContainer, dtuDatum, odiKDatumInDatumContainerShortcut);

#endif