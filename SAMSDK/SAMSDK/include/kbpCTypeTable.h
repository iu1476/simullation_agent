/*   -*- mode: c++ -*-   */
#ifndef kbpCTypeTable_h
#define kbpCTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <kbpCFacilityTag.h>

extern typArchCompEntry kbpCArchEntry();

// The following macros were extracted from the hand-coded kbpCTypeTable.txt


#define TYP_TIX_kbpCBeamProfile        ((TYP_FAC_kbpC << 16) | 0x01)
#define TYP_TIX_kbpCGeneralizedProfile ((TYP_FAC_kbpC << 16) | 0x02)
#define TYP_TIX_kbpCCircularProfile    ((TYP_FAC_kbpC << 16) | 0x03)
#define TYP_TIX_kbpCHexagonalProfile 	((TYP_FAC_kbpC << 16) | 0x04)
#define TYP_TIX_kbpCPipeProfile	((TYP_FAC_kbpC << 16) | 0x05)
#define TYP_TIX_kbpCIbeamProfile	((TYP_FAC_kbpC << 16) | 0x06)
#define TYP_TIX_kbpCBoxProfile	        ((TYP_FAC_kbpC << 16) | 0x07)
#define TYP_TIX_kbpCBeamProfileContainer ((TYP_FAC_kbpC << 16) | 0x08)
#define TYP_TIX_kbpCArbitraryProfile	((TYP_FAC_kbpC << 16) | 0x09)
#define TYP_TIX_kbpCRectangularProfile	((TYP_FAC_kbpC << 16) | 0x0A)
#define TYP_TIX_kbpCLbeamProfile	((TYP_FAC_kbpC << 16) | 0x0B)
#define TYP_TIX_kbpCTbeamProfile	((TYP_FAC_kbpC << 16) | 0x0C)
#define TYP_TIX_kbpCTrapezoidalProfile	((TYP_FAC_kbpC << 16) | 0x0D)
#define TYP_TIX_kbpCBeamProfileContainerShortcut  ((TYP_FAC_kbpC << 16) | 0x0E)
#define TYP_TIX_kbpCBeamProfileContainerIMPLSC    ((TYP_FAC_kbpC << 16) | 0x0F)
#define TYP_TIX_kbpCBeamProfileShortcut           ((TYP_FAC_kbpC << 16) | 0x10)
#define TYP_TIX_kbpCBeamProfileInBeamProfileContainerShortcut  ((TYP_FAC_kbpC << 16) | 0x11)
#define TYP_TIX_kbpCBeamProfileIMPLSC             ((TYP_FAC_kbpC << 16) | 0x12)
#define TYP_TIX_kbpCBeamProfileContainerInModelShortcut  ((TYP_FAC_kbpC << 16) | 0x13)
#define TYP_TIX_kbpCBPCWrapper                    ((TYP_FAC_kbpC << 16) | 0x14)
#endif
