/*   -*- mode: c++ -*-   */
#ifndef kcoCTypeTable_h
#define kcoCTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <kcoCFacilityTag.h>

extern typArchCompEntry kcoCArchEntry();

#define TYP_TIX_kcoCConstraint         ((TYP_FAC_kcoC << 16) | 0x1)
#define TYP_TIX_kcoCEquation           ((TYP_FAC_kcoC << 16) | 0x2)
#define TYP_TIX_kcoCEquationTerm       ((TYP_FAC_kcoC << 16) | 0x3)
#define TYP_TIX_kcoCTie                ((TYP_FAC_kcoC << 16) | 0x4)
#define TYP_TIX_kcoCRigidBody          ((TYP_FAC_kcoC << 16) | 0x5)
#define TYP_TIX_kcoCConstraintContainer  ((TYP_FAC_kcoC << 16) | 0x6)
#define TYP_TIX_kcoCConstraintShortcut ((TYP_FAC_kcoC << 16) | 0x7)
#define TYP_TIX_kcoCConstraintInConstraintContainerShortcut  ((TYP_FAC_kcoC << 16) | 0x8)
#define TYP_TIX_kcoCConstraintIMPLSC   ((TYP_FAC_kcoC << 16) | 0x9)
#define TYP_TIX_kcoCConstraintContainerShortcut  ((TYP_FAC_kcoC << 16) | 0xa)
#define TYP_TIX_kcoCConstraintContainerIMPLSC    ((TYP_FAC_kcoC << 16) | 0xb)
#define TYP_TIX_kcoCEmbeddedRegion     ((TYP_FAC_kcoC << 16) | 0xc)
#define TYP_TIX_kcoCCoupling           ((TYP_FAC_kcoC << 16) | 0xd)
#define TYP_TIX_kcoCDisplayBody        ((TYP_FAC_kcoC << 16) | 0xe)
#define TYP_TIX_kcoCDdbDisplayBody     ((TYP_FAC_kcoC << 16) | 0xf)
#define TYP_TIX_kcoCShellSolidCoupling ((TYP_FAC_kcoC << 16) | 0x10)
#define TYP_TIX_kcoCConstraintContainerInModelShortcut ((TYP_FAC_kcoC << 16) | 0x11)
#define TYP_TIX_kcoCCCWrapper          ((TYP_FAC_kcoC << 16) | 0x12)
#define TYP_TIX_kcoCMPC                ((TYP_FAC_kcoC << 16) | 0x13)
#define TYP_TIX_kcoCDAATie             ((TYP_FAC_kcoC << 16) | 0x14)


#endif
