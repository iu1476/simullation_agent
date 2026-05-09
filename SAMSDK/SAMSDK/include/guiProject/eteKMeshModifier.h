#ifndef eteMeshModifier_h
#define eteMeshModifier_h

#include <rgnFUtils.h>
#include <gmeMeshModifier.h>
#include <gmeSymConst.h>
#include <gmeTypes.h>

#include <gdyCompositeHitSet.h>
#include <cowListInt.h>
#include <cowListUint.h>

#include <shpTypes.h>
#include <BasicConstants.h>


class ftrFeatureList;
class gslPoint;
class dtuDatumCsys;
class ftrPrimaryObject;
class bmeNodeData;
class bmgHitRecord;
class bmeMesh;
class utiCoordCont3D;

class eteKMeshModifier
{
public:
    eteKMeshModifier(ftrFeatureList* flist);
    ~eteKMeshModifier();

public:
    bool BuildScopedSelections(const gdyCompositeHitSet* selection, rgnCSetType entity_type);

    void DeleteElements(
        const ftrPrimaryObject* primary_obj,
        gmeMesh* mesh, 
        gdyCompositeHit* sel,
        bool del_nodes,
        bool update_disc_ents = false
    );

    void MergeNodes(
        const ftrPrimaryObject* primary_obj,
        const gdyCompositeHitSet* selections,
        const double merging_tol,
        bool remove_duplicate_elem,
        bool keepHighLabel = false
    );

    int CreateElements(
        const ftrPrimaryObject* primary_obj,
        const gmeElementTypeConst elemType,
        const cowListInt& nodes,
        const int inst_id,
        const cowListInt& labels
    );

private:
    void BuildRewireMap(const cowListInt& ents_to_delete, cowListInt& ent_map, int orig_num_ents);

private:
    ftrFeatureList* _feature_list;
    gdyCompositeHitSet _selection_list;
};

#endif // ! eteKMeshModifier_h
