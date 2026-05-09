/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: asoK_SymConst.h
//
// Description:
//
//     Symbolic constants used for the assembly
//
#ifndef asoKSymConst_h
#define asoKSymConst_h

//
// Begin Local Includes
//
#include <omuPrimEnum.h>
/* todo
#include <gme_Types.h>
#include <qreK_SymConst.h>
*/
#define asoK_FloatMax 1e15

enum asoKSeparationErrorEnm
{
    asoK_RecalculationSuccess = 0,
    asoK_RegionSpansMultipleInstancesError, 
    asoK_OtherError
};

enum asoKBooleanEnm
{
    asoK_BooleanMerge = 0,
    asoK_BooleanCut
};

enum asoKDomainEnm
{
    asoK_Geometry = 0,
    asoK_Mesh
};

enum asoKBooleanInstEnm
{
    asoK_Suppress = 0,
    asoK_Delete
};

enum asoKVolumeFractionAccuracyEnm
{
    asoK_Low=0,
    asoK_Medium ,
    asoK_High
};

enum asoKVolumeFractionVoidEnm
{
    asoK_Inside=0,
    asoK_Outside 
};

typedef omuPrimEnum<asoKBooleanEnm,1>  asoKBooleanConst;
typedef omuPrimEnum<asoKDomainEnm,1>  asoKDomainConst;
typedef omuPrimEnum<asoKBooleanInstEnm,1>  asoKBooleanInstConst;
/* todo 
typedef omuPrimEnum<gme_MergeNodesEnm,1>  asoK_MergeNodesConst;
*/
typedef omuPrimEnum<asoKVolumeFractionAccuracyEnm,1>  asoKVolumeFractionAccuracyConst;
typedef omuPrimEnum<asoKVolumeFractionVoidEnm,1>  asoKVolumeFractionVoidConst;


#endif
