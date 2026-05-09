/* -*- mode: c++ -*- */
#ifndef kloCLabels_h
#define kloCLabels_h


// Begin local includes

#include <kloCTypeTable.h>
#include <utiTranslationMap.h>
#include <omiSingleton.h>

class  kloCLoadTypeLabelMap : public utiTranslationMap, public omiSingleton<kloCLoadTypeLabelMap>
{
    friend class omiSingleton<kloCLoadTypeLabelMap>;
    kloCLoadTypeLabelMap();
};

#endif  // kloC_Labels_h
