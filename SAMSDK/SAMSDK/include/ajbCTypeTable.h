#ifndef ajbCTypeTable_h
#define ajbCTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <ajbCFacilityTag.h>

extern typArchCompEntry ajbCArchEntry();

#define TYP_TIX_ajbCJob                 ((TYP_FAC_ajbC << 16) | 0x1)
#define TYP_TIX_ajbCModelJob            ((TYP_FAC_ajbC << 16) | 0x2)
#define TYP_TIX_ajbCInputFileJob        ((TYP_FAC_ajbC << 16) | 0x3)
#define TYP_TIX_ajbCMessage             ((TYP_FAC_ajbC << 16) | 0x4)
#define TYP_TIX_ajbCListMessage         ((TYP_FAC_ajbC << 16) | 0x5)
#define TYP_TIX_ajbCQueue               ((TYP_FAC_ajbC << 16) | 0x6)
#define TYP_TIX_ajbCAdaptivity          ((TYP_FAC_ajbC << 16) | 0x7)
#define TYP_TIX_ajbCRuleResult          ((TYP_FAC_ajbC << 16) | 0x8)
#define TYP_TIX_ajbCRuleResultContainer ((TYP_FAC_ajbC << 16) | 0x9)
#define TYP_TIX_ajbCIteration           ((TYP_FAC_ajbC << 16) | 0xA)
#define TYP_TIX_ajbCIterationContainer  ((TYP_FAC_ajbC << 16) | 0xB)
#define TYP_TIX_ajbCIndicatorResult          ((TYP_FAC_ajbC << 16) | 0xC)
#define TYP_TIX_ajbCIndicatorResultContainer ((TYP_FAC_ajbC << 16) | 0xD)
#define TYP_TIX_ajbCErrorIndicatorResult     ((TYP_FAC_ajbC << 16) | 0xE)
#define TYP_TIX_ajbCCoexecution          ((TYP_FAC_ajbC << 16) | 0xF)
#define TYP_TIX_ajbCCoexecutionContainer ((TYP_FAC_ajbC << 16) | 0x10)
#define TYP_TIX_ajbCJobContainer         ((TYP_FAC_ajbC << 16) | 0x11)
#define TYP_TIX_ajbCOptimization         ((TYP_FAC_ajbC << 16) | 0x12)
#define TYP_TIX_ajbCOptimizationContainer        ((TYP_FAC_ajbC << 16) | 0x13)

#endif
