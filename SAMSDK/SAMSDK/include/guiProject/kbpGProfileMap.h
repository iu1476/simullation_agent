/* -*- mode: c++ -*- */
#ifndef kbpGProfileMap_h
#define kbpGProfileMap_h

#include <cowListString.h>

// Enumerations

enum kbpGProfileMapEnum
{
    kbpG_UNDEFINED_PROFILE = 0,
    kbpG_BOX_PROFILE,
    kbpG_GENERALIZED_PROFILE,
    kbpG_PIPE_PROFILE,
    kbpG_CIRCLE_PROFILE,
    kbpG_RECTANGLE_PROFILE,
    kbpG_HEXAGON_PROFILE,
    kbpG_I_BEAM_PROFILE,
    kbpG_L_BEAM_PROFILE,
    kbpG_T_BEAM_PROFILE,
    kbpG_TRAPEZOID_PROFILE,
    kbpG_ARBITRARY_PROFILE
};

// Class definition

class kbpGProfileMap
{
public:
    kbpGProfileMap();
    ~kbpGProfileMap();

    // Return and destroy instance for this singleton
    static const kbpGProfileMap* TheInstance();
    static void Finalize();

    // Functions for getting menu titles
    const cowListString& ProfileTitles() const { return profileTitles; }

    const QString& ProfileTitles(uint i) const { return profileTitles.ConstGet(i); }
    kbpGProfileMapEnum GetShapeFromMap(unsigned int position);

private:
    static kbpGProfileMap* theInstance;
    // Special data members
    cowListString profileTitles;
};

#endif    // kbpGProfileMap_h