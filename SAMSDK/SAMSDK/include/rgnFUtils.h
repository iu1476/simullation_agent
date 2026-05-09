/* -*- mode: c++ -*- */
#ifndef rgnFUtils_h
#define rgnFUtils_h
// Begin Local Includes

#include <omuVarrayInt.h>
#include <bdoTypes.h>
#include <cowList.h>
#include <cowMapInt2ArrayString.h>
#include <QString>
/* todo
#include <gmlInstanceGC.h>
*/
#include <rgnFSet.h>
/* todo
#include <rgnFGeomSet.h>
*/
#include <rgnFMeshSet.h>
#include <rgnFTypeTable.h>
#include <rgnCSetType.h>
#include <rgnCSpaceDimBits.h>
//
// Forward Declarations
//
class ftrPrimaryObject;
class ftrFeatureList;
class gmlGeometricModel;
class rgnCRegion;
class omiBlkBitVect;
class bmeMesh;

// Class definition
//

class rgnFUtils
{
public:

    // usage rgnF_GeomRegionListIT rlist = rgnF_Util::GetRegions(,)
    // Returns all sets and surfaces
    static cowListInt GetGeomRegionIds(
        const ftrFeatureList& obj,
        bool collect_sets = true,
        bool collect_surfs = true);

    static cowListInt GetGeomSetIds(
        const ftrFeatureList& obj);

    static cowListInt GetGeomSurfaceIds(
        const ftrFeatureList& obj);

    // usage rgnF_MeshRegionListIT rlist = rgnF_Util::GetRegions(,)
    // Returns all sets and surfaces
    static cowListInt GetMeshRegionIds(
        const ftrFeatureList& obj,
        bool collect_sets = true,
        bool collect_surfs = true);

    static cowListInt GetMeshSetIds(
        const ftrFeatureList& obj);

    static cowListInt GetMeshSurfaceIds(
        const ftrFeatureList& obj);

    // Get names
    static cowListString GetRegionNames(
        const ftrPrimaryObject& po,
        bool collect_sets = true,
        bool collect_surfs = true);

    // Get ids
    static cowListInt GetRegionIds(
        const ftrFeatureList& fl,
        bool collect_sets = true,
        bool collect_surfs = true);

    /// Get only geom and mesh sets not surfaces
    static cowListInt GetSetIds(const ftrFeatureList& fl);
    static cowListString GetSetNames(const ftrFeatureList& fl);

    static bool GetUniqueSetName(const ftrFeatureList& fl,
        const QString& iSetName,
        QString& ioUniqueSetName);

	static bool CreateUniqueSetName(const ftrFeatureList& fl,
		const QString& iSetName,
		QString& ioUniqueSetName);


    /// Get only surfaces
    static cowListInt GetSurfaceIds(const ftrFeatureList& fl);
    static cowListString GetSurfaceNames(const ftrFeatureList& fl);

	static bool CreateUniqueSurfaceName(const ftrFeatureList& fl,
		const QString& iSurfaceName,
		QString& ioUniqueSurfaceName);

    // Get Set
    static const rgnFSet* GetSet(const ftrFeatureList& fl,
        const QString& name);


    // Get Surface
    static const rgnFSet* GetSurface(const ftrFeatureList& fl,
        const QString& name);

    static const rgnFSet* GetRegion(const ftrFeatureList& fl,
        int set_id);

    // non const versions

    // Get Set
    static rgnFSet* GetSet(ftrFeatureList& fl,
        const QString& name);


    // Get Surface
    static rgnFSet* GetSurface(ftrFeatureList& fl,
        const QString& name);

    static rgnFSet* GetRegion(ftrFeatureList& fl,
        int set_id);

    static void ConvertNodeIndicesToLabels(cowListInt& ids,
        const bmeMesh* mesh);
    static void ConvertElemIndicesToLabels(cowListInt& ids,
        const bmeMesh* mesh);
    static int GetUserElementLabels(const bmeMesh*, int elemIndex);
    static int GetUserNodeLabels(const bmeMesh*, int nodeIndex);

    static void RemoveInstanceEntitiesFromSet(ftrFeatureList& flist,
        const omiBlkBitVect& instIds);


    /* todo
    static void AttachReinforcementInfo(ftrFeatureList& flist,
        gmlListComponent& comps,
        omuVarrayInt& instIds,
        cowMapInt2ArrayString& reinfs);
        */
    static void RegionDeletedCB(const ftrFeatureList& flist,
        const rgnFSet& set);

    static void RegionRenamedCB(const ftrFeatureList& flist,
        const rgnFSet& set,
        const QString& newName);

    static void GetNewSetSurfName(
        const ftrFeatureList& flist,
        const QString&,
        const QString&,
        QString&
    );

    static bool SetSurfNameExists(
        const ftrFeatureList& flist,
        const QString&,
        const QString&,
        bool& exact
    );


    const QString GetUniqueSetSurfName(const ftrFeatureList& flist,
        const cowListString& iSetNames,
        const QString& iSubSetSurfName,
        int& iNumber);
};


// This function gets the space for the page number and updates space argumnet
// using the enums defined in rgnC_Types.h
//assumes all the instances has same space
void rgnFUpdateSpaceForInstance(const ftrFeatureList* erep, rgnCSpaceBits& space);

void rgnFUpdateSpaceUsingGM(const gmlGeometricModel* gm, rgnCSpaceBits& space);

// Convert bdo_Space to rgnC_space
void rgnFSetSpace(bdoSpace s, rgnCSpaceBits& space);

#endif  // #ifdef rgnFUtils_h