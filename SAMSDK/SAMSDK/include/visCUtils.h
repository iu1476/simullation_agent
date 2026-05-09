/* -*- mode: c++ -*- */
#ifndef visCUtils_h
#define visCUtils_h

//
// Begin local includes
//
#include <cowListString.h>
#include <visCEnums.h>

//
// Forward declarations
//
class g3dColor;

//
// utility functions
//

void visCGetUserOutputColors(
    int numLevels,
    cowListString& output,
    const cowListString&
);

void visCGetUserOutputColors(
    int numLevels,
    g3dColor* colorMap,
    const cowListString&
);

void visCGetBuiltinOutputColors(
    int numLevels,
    cowListString& output,
    float alpha,
    visCContourSpectrumEnm type
);

void visCGetBuiltinOutputColors(
    int numLevels,
    g3dColor* colorMap,
    float alpha,
    visCContourSpectrumEnm type
);

bool visCIsNameReservedForBuiltInSpectrum(const QString& name);

#endif // visCUtils_h
