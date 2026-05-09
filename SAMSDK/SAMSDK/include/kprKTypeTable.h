/*   -*- mode: c++ -*-   */
#ifndef kprKTypeTable_h
#define kprKTypeTable_h

// Begin local includes

/* todo
#include <typTypeTables.h>
*/
#include <typArchitecture.h>
#include <kprKFacilityTag.h>

/* todo
extern typ_ArchCompEntry kprK_ArchEntry();
*/

// The following macros were extracted from the hand-coded kprK_TypeTable.txt

#define TYP_TIX_kprK_Step		((TYP_FAC_kprK << 16) | 0x1)
#define TYP_TIX_kprK_InitialStep	((TYP_FAC_kprK << 16) | 0x2)
#define TYP_TIX_kprK_AnalysisStep	((TYP_FAC_kprK << 16) | 0x3)
#define TYP_TIX_kprK_StepContainer      ((TYP_FAC_kprK << 16) | 0x4)
#define TYP_TIX_kprK_StepRepositoryBase ((TYP_FAC_kprK << 16) | 0x5)
#define TYP_TIX_kprK_TimePointCont      ((TYP_FAC_kprK << 16) | 0x6)

#endif