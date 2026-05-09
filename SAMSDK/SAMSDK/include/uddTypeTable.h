#ifndef uddTypeTable_h
#define uddTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <uddFacilityTag.h>

extern typArchCompEntry uddArchEntry();

#define TYP_TIX_uddUserData                                   ((TYP_FAC_udd << 16) | 0x1)
#define TYP_TIX_uddUserDataIMPLSC                             ((TYP_FAC_udd << 16) | 0x2) 
#define TYP_TIX_uddUserDataInUserDataContainerShortcut        ((TYP_FAC_udd << 16) | 0x3)
#define TYP_TIX_uddUserXYDataContainerIMPLSC                  ((TYP_FAC_udd << 16) | 0x4)
#define TYP_TIX_uddUserXYDataContainerInUserDataShortcut      ((TYP_FAC_udd << 16) | 0x5)
#define TYP_TIX_uddUserXYDataContainer                        ((TYP_FAC_udd << 16) | 0x6)
#define TYP_TIX_uddUserXYData                                 ((TYP_FAC_udd << 16) | 0x7)
#define TYP_TIX_uddUserXYDataIMPLSC                           ((TYP_FAC_udd << 16) | 0x8)
#define TYP_TIX_uddPairEntry                                  ((TYP_FAC_udd << 16) | 0x9)
#define TYP_TIX_uddUserDataShortcut                           ((TYP_FAC_udd << 16) | 0xa)
#define TYP_TIX_uddUserXYDataShortcut                         ((TYP_FAC_udd << 16) | 0xb)
#define TYP_TIX_uddUserXYDataContainerShortcut                ((TYP_FAC_udd << 16) | 0xc)
#define TYP_TIX_uddUserXYDataInCShortcut                      ((TYP_FAC_udd << 16) | 0xd)
#define TYP_TIX_uddUserDataContainerShortcut                  ((TYP_FAC_udd << 16) | 0xe)
#define TYP_TIX_uddUserDataContainerIMPLSC                    ((TYP_FAC_udd << 16) | 0xf)
#define TYP_TIX_uddAnnotationOdbShortcut                      ((TYP_FAC_udd << 16) | 0x10)
#define TYP_TIX_uddAnnotationIMPLSC                           ((TYP_FAC_udd << 16) | 0x11)
#define TYP_TIX_uddAnnotationInAnnotationContainerOdbShortcut ((TYP_FAC_udd << 16) | 0x12)
#define TYP_TIX_uddAnnotationContainerOdbShortcut             ((TYP_FAC_udd << 16) | 0x13)
#define TYP_TIX_uddAnnotationContainerInUserDataShortcut      ((TYP_FAC_udd << 16) | 0x14)
#define TYP_TIX_uddAnnotationContainterIMPLSC                 ((TYP_FAC_udd << 16) | 0x15)
#define TYP_TIX_uddCustomData                                 ((TYP_FAC_udd << 16) | 0x16)
#define TYP_TIX_uddCustomDataIMPLSC                           ((TYP_FAC_udd << 16) | 0x17) 
#define TYP_TIX_uddCustomDataInCustomDataContainerShortcut    ((TYP_FAC_udd << 16) | 0x18)
#define TYP_TIX_uddCustomDataShortcut                         ((TYP_FAC_udd << 16) | 0x19)
#define TYP_TIX_uddCustomDataContainerShortcut                ((TYP_FAC_udd << 16) | 0x1a)
#define TYP_TIX_uddCustomDataContainerIMPLSC                  ((TYP_FAC_udd << 16) | 0x1b)

#endif
