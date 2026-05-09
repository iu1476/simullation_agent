/*   -*- mode: c++ -*-   */
#ifndef kinCLabels_h
#define kinCLabels_h

// Includes

// Begin local includes

#include <utiTranslationMap.h>
#include <omiSingleton.h>


class  kinCInteractionTypeLabelMap:public utiTranslationMap,
                     public omiSingleton<kinCInteractionTypeLabelMap>
{
    friend class omiSingleton<kinCInteractionTypeLabelMap>;
    kinCInteractionTypeLabelMap();
      
};



class  kinCIPTypeLabelMap:public utiTranslationMap,
                     public omiSingleton<kinCIPTypeLabelMap>
{
    friend class omiSingleton<kinCIPTypeLabelMap>;
    kinCIPTypeLabelMap();
      
};



class  kinCSurfLabelMap:public utiTranslationMap,
                     public omiSingleton<kinCSurfLabelMap>
{
    friend class omiSingleton<kinCSurfLabelMap>;
    kinCSurfLabelMap();
      
};



#endif // kinCLabels_h
