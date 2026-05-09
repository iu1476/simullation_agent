#ifndef kseCTransverseShearBeamShortcut_h
#define kseCTransverseShearBeamShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
class kseCTransverseShearBeam;
class kseCSection;

ddrSHORTCUT_DECL(kseCTransverseShearBeam, kseCTransverseShearBeamShortcut);
ddrMEMBER_SHORTCUT_DECL(kseCSection, kseCTransverseShearBeam, kseCTransverseShearBeamInSectionShortcut);

#endif