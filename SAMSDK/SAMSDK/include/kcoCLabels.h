/* -*- mode: c++ -*- */
#ifndef kcoCLabels_h
#define kcoCLabels_h


// Begin local includes

#include <kcoCTypeTable.h>
#include <utiTranslationMap.h>
#include <omiSingleton.h>

class  kcoCConstraintTypeLabelMap : public utiTranslationMap, public omiSingleton<kcoCConstraintTypeLabelMap>
{
    friend class omiSingleton<kcoCConstraintTypeLabelMap>;
	kcoCConstraintTypeLabelMap();
};

#endif  // kloC_Labels_h
