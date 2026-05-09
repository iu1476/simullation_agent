/* -*- mode: c++ -*- */
#ifndef gdyUtils_h
#define gdyUtils_h

// Includes

// Begin local includes
#include <cowListInt.h>
#include <cowListString.h>
/*todo
#include <gdyReinforcement.h>
*/
class omiBlkBitVect;
class gdyCompositeHitSet;
class gdyCompositeHit;
class gdySingleCompHit;

// create a sequence-based command string, e.g. v[M:N]+v[O:P]
QString gdyCreateCommandSequence(
    const QString& varName,           // name of the repository 'v'
    const cowListInt& inp_ids    // array of ids (hopefully in asc. order)
);

// create a sequence-based command 
QString gdyCreateCommandSequenceInMask
(
    const QString& varName,           // name of the repository 'v'
    const cowListInt& inp_ids    // array of ids (hopefully in asc. order)
);

void gdyGetMaskFromString(const cowListString& maskList, omiBlkBitVect& bitVector);

QString gdycreateCommandSequence(
    const QString& varName,           // name of the repository 'v'
    const omiBlkBitVect& inp_ids,    // array of ids (hopefully in asc. order)
    int offset = 0
);

QString gdyCreateCommandSequenceInMask (
    const QString& varName,           // name of the repository 'v'
    const omiBlkBitVect& inp_ids,    // array of ids (hopefully in asc. order)
    int offset = 0
);

QString gdyCreateCommandSequenceInInput(
	const QString& varName,
	int offset,
	const QString & label // 直接使用传入的标签列表
);
void gdyConvertToBitVecHits(const gdyCompositeHitSet& origHitSet, gdyCompositeHitSet& newHitSet);

void gdyConvertToCowInts(const gdyCompositeHit* comphit, cowListInt& cowlist);

gdySingleCompHit* gdyGetClosestZsortHitFromHitSet(const gdyCompositeHitSet* hitSet, double tol);

// Returns true if the composite hit set contains a skin or stringer
bool gdyHasReinforcements(const gdyCompositeHitSet& hits);

// Resets the reinforcement data on the hit based on geometry / mesh
void gdyResetReinforcements(gdyCompositeHitSet& hits);

// Returns true if the composite hit set contains a skin or stringer
// and a non-skin or non-stringer based entity
bool gdyHasReinforcementsAndNonReinf(const gdyCompositeHitSet& hits);

/// adds formatted contents of hit set to string buffer
/// for example "1 cell" ... assumes only 1 type
void gdyPrintEntities(gdyCompositeHitSet& hits, QString& buf);
// as above, but multiline and multiple type with prepended line
void gdyPrintAllEntities(gdyCompositeHitSet& hits, QString& buf, QString& prepend);

void gdyPopulatePrefixStrings(cowListString& prefix);
void gdyPrintAllEntitiesFromContentCount(int* nums, QString& buf, QString& prepend);

#endif  // #ifdef gdyutils_h
