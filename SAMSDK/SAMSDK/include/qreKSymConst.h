/* -*- mode: c++ -*- */
#ifndef qreKSymConst_h
#define qreKSymConst_h

//
// Begin Local Includes
//
#include <omuPrimEnum.h>


enum asoKContactSearchDomainEnm
{
    asoK_GeometrySearchDomain = 0,
    asoK_MeshSearchDomain,
    asoK_HybridSearchDomain
};

typedef omuPrimEnum<asoKContactSearchDomainEnm,1> asoKContactSearchDomainConst;


#endif
