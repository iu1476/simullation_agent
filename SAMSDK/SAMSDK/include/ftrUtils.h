/* -*- mode: c++ -*- */
#ifndef ftrUtils_h
#define ftrUtils_h

//
// Includes
//

// Begin local includes
class QString;
class ftrEvaluatedDatum;
class ftrEvaluatedRep;
class ftrFeature;
class ftrFeatureList;

ftrEvaluatedDatum* ftrGetEvalDatum(int instId, const ftrEvaluatedRep& erep);

/// should the feature be included by the auto-caching scheme when counting
/// the number of features regenerated since the last stored state?
bool ftrUseFeatureInCache(const ftrFeature* ftr,
			   const ftrFeatureList* flist,
			   bool ignoreVT = true);

int ftrInstIdFromName(const ftrFeatureList* flist, 
                       const QString& instName);

bool ftrIsPartitionFeature( const ftrFeature & feat );
bool ftrIsDatumFeature( const ftrFeature & feat );
bool ftrIsCreateVirtualTopologyFeature( const ftrFeature & feat );
bool ftrIsVirtualTopologyFeature( const ftrFeature & feat );
bool ftrIsRegionFeature(const ftrFeature & feat );

///
// Checks if the given instance is a display body.
//
// featList - in - Reference to the feature list.
// iInstId  - in - Id of the instance.
//
bool ftrIsDisplayBody( const ftrFeatureList & featList,
                        int                     iInstId );

bool
ftrGetUniqueFeatureName(const ftrFeatureList &flist,
                         const QString& iFtrName,
                         QString& oUniqueFtrName);

bool
ftrHasAttachments(const ftrFeatureList &flist);

// bool ftrCheckLockedStatus(ftrFeatureList& flist, int instId,
// 			   cmdC_FeatureException& exc);

    

#endif
