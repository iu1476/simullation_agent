#ifndef ptoCTypeTable_h
#define ptoCTypeTable_h

// Begin local includes
#include <typArchitecture.h>
#include <typTypeTables.h>
#include <ptoCFacilityTag.h>

#define TYP_TIX_ptoCPartAttribute           ((TYP_FAC_ptoC << 16) | 0x0001)
#define TYP_TIX_ptoCPartAttributeList       ((TYP_FAC_ptoC << 16) | 0x0002)
#define TYP_TIX_ptoCSectionAssignment       ((TYP_FAC_ptoC << 16) | 0x0003)
#define TYP_TIX_ptoCMaterialOrientation     ((TYP_FAC_ptoC << 16) | 0x0004)
#define TYP_TIX_ptoCBeamOrientation         ((TYP_FAC_ptoC << 16) | 0x0005)
#define TYP_TIX_ptoCPartAttributeArrayImpl  ((TYP_FAC_ptoC << 16) | 0x0006)
#define TYP_TIX_ptoCPartAttributeIMPLSC     ((TYP_FAC_ptoC << 16) | 0x0007)
#define TYP_TIX_ptoCPartAttributeShortcut   ((TYP_FAC_ptoC << 16) | 0x0008)
#define TYP_TIX_ptoCPartAttributeInPartAttributeListShortcut ((TYP_FAC_ptoC << 16) | 0x0009)
#define TYP_TIX_ptoCPartAttributeListIMPLSC ((TYP_FAC_ptoC << 16) | 0x000a)
#define TYP_TIX_ptoCPartAttributeListShortcut  ((TYP_FAC_ptoC << 16) | 0x000b)
#define TYP_TIX_ptoCConnectorOrientation    ((TYP_FAC_ptoC << 16) | 0x000c)
#define TYP_TIX_ptoCCompositeLayupContainerBase ((TYP_FAC_ptoC << 16) | 0x0d)
#define TYP_TIX_ptoCCompositeLayupContainer ((TYP_FAC_ptoC << 16) | 0x000e)
#define TYP_TIX_ptoCCompositeLayup          ((TYP_FAC_ptoC << 16) | 0x000f)
#define TYP_TIX_ptoCCompositeLayupContainerShortcut   ((TYP_FAC_ptoC << 16) | 0x0011)
#define TYP_TIX_ptoCCompositeLayupContainerIMPLSC     ((TYP_FAC_ptoC << 16) | 0x0012)
#define TYP_TIX_ptoCCompositeLayupShortcut            ((TYP_FAC_ptoC << 16) | 0x13)
#define TYP_TIX_ptoCLayupInLayupContainerShortcut     ((TYP_FAC_ptoC << 16) | 0x14)
#define TYP_TIX_ptoCCompositeLayupIMPLSC              ((TYP_FAC_ptoC << 16) | 0x15)
#define TYP_TIX_ptoCCompositePlyContainer             ((TYP_FAC_ptoC << 16) | 0x16)
#define TYP_TIX_ptoCCompositePly                      ((TYP_FAC_ptoC << 16) | 0x17)
#define TYP_TIX_ptoCCompositePlyContainerShortcut     ((TYP_FAC_ptoC << 16) | 0x18)
#define TYP_TIX_ptoCCompositePlyContainerIMPLSC       ((TYP_FAC_ptoC << 16) | 0x19)
#define TYP_TIX_ptoCCompositePlyShortcut              ((TYP_FAC_ptoC << 16) | 0x1a)
#define TYP_TIX_ptoCCompositePlyInCompositePlyContainerShortcut  ((TYP_FAC_ptoC << 16) | 0x1b)
#define TYP_TIX_ptoCCompositePlyIMPLSC                ((TYP_FAC_ptoC << 16) | 0x1c)
#define TYP_TIX_ptoCCompositeLayupContainerInModelShortcut ((TYP_FAC_ptoC << 16) | 0x1d)
#define TYP_TIX_ptoCBeamOffset         ((TYP_FAC_ptoC << 16) | 0x1e)
#define TYP_TIX_ptoCPlate			   ((TYP_FAC_ptoC << 16) | 0x1f)
extern typArchCompEntry ptoCArchEntry();

#endif
