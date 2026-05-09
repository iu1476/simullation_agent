/* -*- mode: c++ -*- */
#ifndef kfdCLabels_h
#define kfdCLabels_h

// Begin local includes
#include <kfdCTypeTable.h>
#include <utiTranslationMap.h>
#include <omiSingleton.h>

class  kfdCLabelMap:public utiTranslationMap, public omiSingleton<kfdCLabelMap>
{
    friend class omiSingleton<kfdCLabelMap>;
    kfdCLabelMap();
};

#endif  // kfdCLabels_h
