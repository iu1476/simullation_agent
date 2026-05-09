/*   -*- mode: c++ -*-   */
#ifndef kbcCLabels_h
#define kbcCLabels_h


// Begin local includes

#include <kbcCTypeTable.h>
#include <utiTranslationMap.h>
#include <omiSingleton.h>

class  kbcCBCTypeLabelMap:public utiTranslationMap,
                     public omiSingleton<kbcCBCTypeLabelMap>
{
    friend class omiSingleton<kbcCBCTypeLabelMap>;
    kbcCBCTypeLabelMap();
      
};

#endif  // kbcCLabels_h
