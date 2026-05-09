#ifndef __CM2_STDAFX__
#define __CM2_STDAFX__

#ifdef _MSC_VER
#  if (_MSC_VER >= 1400)
#     pragma warning (disable : 4996)           // Disable "unsafe" MSVC warnings.
#  endif
#endif


#ifdef _WINDOWS
// CM2 MATH1
#include "math1.h"
#include "math1ops.h"

// CM2 MESHTOOLS AUXILIARY LIBS
#include "meshtools.h"
#include "meshtools1d.h"
#include "meshtools2d.h"

// CM2 SURFACE REMESHER.
#include "surfremesh_q4.h"
#include "surfremesh_t3.h"
#include "quadmesh_iso.h"
#include "quadmesh_aniso.h"

#include "cm2license.h"

using namespace cm2;
#endif
#endif
