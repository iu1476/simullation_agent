/*   -*- mode: c++ -*-   */
#ifndef kprCLabels_h
#define kprCLabels_h

// Includes

// Begin local includes

#include <kprCTypeTable.h>
#include <utiTranslationMap.h>
#include <thrGlobalSingleton.h>


class kprCProcedureTypeLabelMap :
    public utiTranslationMap,
    public thrGlobalSingleton<kprCProcedureTypeLabelMap>
{
    friend class thrGlobalSingleton<kprCProcedureTypeLabelMap>;
    kprCProcedureTypeLabelMap();

};

class kprCAdptMeshConsTypeLabelMap : 
    public utiTranslationMap,
    public thrGlobalSingleton<kprCAdptMeshConsTypeLabelMap>
{
    friend class thrGlobalSingleton<kprCAdptMeshConsTypeLabelMap>;
    kprCAdptMeshConsTypeLabelMap();

};

#endif  // kprCLabels_h