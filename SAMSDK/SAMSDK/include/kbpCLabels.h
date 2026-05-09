/*   -*- mode: c++ -*-   */
#ifndef kbpCLabels_h
#define kbpCLabels_h

// Includes

// Begin local includes

#include <kbpCBeamProfile.h>
#include <utiTranslationMap.h>
#include <omiSingleton.h>


class kbpCBeamProfileLabelMap : public utiTranslationMap,
    public omiSingleton<kbpCBeamProfileLabelMap>
{
    friend class omiSingleton<kbpCBeamProfileLabelMap>;
    kbpCBeamProfileLabelMap();

};

class kbpCBeamProfileDescriptionMap : public utiTranslationMap,
    public omiSingleton<kbpCBeamProfileDescriptionMap>
{
    friend class omiSingleton<kbpCBeamProfileDescriptionMap>;
    kbpCBeamProfileDescriptionMap();

};

#endif // kbpCLabels_h