/* -*- mode: c++ -*- */
#ifndef kpfCFieldTypeLabelMap_h
#define kpfCFieldTypeLabelMap_h


// Begin local includes

#include <kpfCTypeTable.h>
#include <utiTranslationMap.h>
#include <omiSingleton.h>

class  kpfCFieldTypeLabelMap:public utiTranslationMap,
                     public omiSingleton<kpfCFieldTypeLabelMap>
{
    friend class omiSingleton<kpfCFieldTypeLabelMap>;
    kpfCFieldTypeLabelMap();
      
};




#endif  // kpfCFieldTypeLabelMap_h
