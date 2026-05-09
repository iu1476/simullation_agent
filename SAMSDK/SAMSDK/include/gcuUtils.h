/* -*- mode: c++ -*- */
#ifndef gcuUtils_h
#define gcuUtils_h

// Includes

// Begin local includes
#include <gcuScene.h>

// Forward Declarations
class gdyHitRecord;
class gslDot;
class gslStLine;
class QString;
class gslPlane;
class gslStLine;
class gslDot;
class gslMatrix;
class omuPrimTuple;
class omuArguments;
class ftrPrimaryObject;
class ftrFeatureList;
class gmlFaceGI;
class dtuDatumPlane;

// Function Declaration
gcuScene* gcuGetCurrentScene(bool force = true);

gdyHitRecord* gcuCreateHitRecord(const gslDot& dot);

/// Create gslPlane from arguments with repr
gslPlane*
gcuCreateGslPlane(
    const ftrPrimaryObject* po,///< If null will find primary object
    omuPrimTuple& tuple,
    const QString& planeKey,
    const QString& sideKey,
    QString& repr,
    bool readFlip = false,
    bool onlyPlanar = true
);

gdyHitRecord* gcuCreateHitRecord(const gslStLine& line);
/// Create gslStLine from arguments with repr
gslStLine* gcuCreateGslLine(const ftrPrimaryObject* flist,///< If null will find primary object
    omuPrimTuple& args,
    const QString& lineKeyword,
    const QString& sideKeyword,
    QString& repr,
    bool readFlip = false
);

gslDot* gcuCreateGslDot(const ftrPrimaryObject* po,///< If null will find primary object
    omuPrimTuple& tuple,
    const QString& key);

void gcuUpdateSimilarPartScenes(gcuScene*& scene);  // updates PART scenes where same part shown

#endif  // #ifdef gcuUtils_h