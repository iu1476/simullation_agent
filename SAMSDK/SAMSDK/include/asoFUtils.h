/* -*- mode: c++ -*- */
#ifndef asoFUtils_h
#define asoFUtils_h

//
// Begin Local Includes
//
#include <cowListString.h>
#include <cowListInt.h>
/* todo
#include <gml_BoolMap.h>
*/
#include <ptoKPartRepository.h>

//
// Forward Declarations
//
class asoFPartInstance;
class asoFCollector;
class ftrPrimaryObject;
class ftrFeatureList;
class gslMatrix;
class gmeMesh;
class omiBlkBitVect;

//
// Class definition
//
class asoFUtils
{
public:

    ///
    //  Returns number of instances in the assembly primary object.
    //
    //  primObj - in - Reference to the assembly primary object.
    //
    static uint NmrInstances( const ftrPrimaryObject & primObj );

    ///
    // Returns number of constraints associated with the given instance. By
    // default, returns total number of constraints in assembly.
    //
    // pPrimObj - in - Pointer to the assembly primary object.
    // iInstId  - in - Id of the instance.
    //
    static uint NmrConstraints( const ftrFeatureList * pPrimObj,
                                uint                    iInstId = 0 );

    ///
    // Returns list of constraint ids associated with the given instance. By
    // default returns all the constraint ids in the assembly.
    //
    // pPrimObj - in - Pointer to the assembly primary object.
    // iInstId  - in - Id of the instance.
    //
    static cowListInt GetConstraintIds( const ftrFeatureList * pPrimobj,
                                         uint                    iInstId = 0 );

    ///
    // Returns list of constraint names associated with the given instance. By
    // default returns all the constraint names in the assembly.
    //
    // pPrimObj - in - Pointer to the assembly primary object.
    // iInstId  - in - Id of the instance.
    //
    static cowListString GetConstraintNames(
                                        const ftrFeatureList * pPrimObj,
                                        uint                    iInstId = 0 );

    ///
    // Returns the pointer to the part instance with the given id.
    //
    // primObj - in - Reference to the assembly primary object.
    // iInstId - in - Id of the instance.
    //
    static const asoFPartInstance* ConstGetPartInstance( 
                                           const ftrPrimaryObject & primObj, 
                                           uint                      iInstId );

    ///
    // Returns the pointer to the collector associated with the instance.
    //
    // featList - in - Reference to the assembly feature list.
    // iInstId  - in - Id of the instance.
    //
    static const asoFCollector* ConstGetCollector(
                                            const ftrFeatureList & featList,
                                            int                     iInstId );

    ///
    // Returns number of nodes in the mesh associated with the instance.
    //
    // featList - in - Reference to the assembly feature list.
    // iInstId  - in - Id of the instance.
    //
    static int NumNodesInMesh( const ftrFeatureList & featList,
                               int                     iInstId );

    ///
    // Update any mesh sets in the assembly that reference nodes/elems in the
    // given instance, by comparing the new mesh with the old.
    //
    // featList - in - Reference to the assembly feature list.
    // iInstId  - in - Id of the instance.
    // pNewMesh - in - Pointer to the new mesh.
    //
    static void UpdateMeshSets(const ftrFeatureList & flist,
                               int                     iInstId,
                               const gmeMesh        * pNewMesh );

    ///
    // Checks the validity of the part.
    //
    // partRepos   - in  - Reference to the part repository.
    // partName    - in  - Name of the part.
    // featList    - in  - Reference to the assembly feature list.
    // lightWeight - in  - Flag to indicate if it is a light weight instance.
    // iInstId     - in  - Instance id to be ignored during space check. -1
    //                     implies consider all the instances.
    // scErrorMsg  - out - Error message.
    //
    static bool CheckPartValidity( const ptoKPartRepository & partRepos,
                                   const QString          & partName,
                                   const ftrFeatureList     & featList,
                                   bool                        lightWeight,
                                   int                         iInstId,
                                   QString                & scErrorMsg );


    ///
    // Checks if the all the instances in the assembly is in the given
    // list of instance ids.
    //
    // featList   - in  - Reference to the assembly feature list.
    // vInstId    - in  - List of instance ids to be verified.
    // vInstIdAll - out - All the instance identifiers in the assembly.
    //
    static bool InstancesFormCompleteSet( const ftrFeatureList & featList,
                                          const omiBlkBitVect  & vInstId,
                                          omiBlkBitVect        & vInstIdAll );

    ///
    // Get list of feature ids of geometric features that modify the given
    // list of instances.
    //
    // featList - in  - Reference to the assembly feature list.
    // vInstId  - in  - List of instance ids to be verified.
    // vFeatId  - out - List of geometric feature ids modifying the given
    //                  list of instances.
    //
    static void GetGeometricFeaturesIds(const ftrFeatureList & featList,
                                        const omiBlkBitVect  & vInstId,
                                        omiBlkBitVect        & vFeatId );

    ///
    // Creates a part instance using the given data.
    //
    // scInstName   - in - Name of the instance.
    // part         - in - Reference to the associated part.
    // partRepos    - in - Reference to the part repository.
    // xForm        - in - Transform associated with the instance.
    // qLightWeight - in - Flag to indicate if it is dependent or independent
    //                     instance.
    //
    // qRegenConsts - in - Flag to specify if the constraints have to be
    //                     regenerated together or as in the feature list.
    //
    static asoFPartInstance* CreateInstance(
                                    ftrFeatureList           & featList,
                                    const QString          & scInstName,
                                    const QString          & scModelName,
                                    const ptoKPart           & part,
                                    const ptoKPartRepository & partRepos,
                                    const gslMatrix          & xForm,
                                    bool                        qLightWeight,
                                    bool                        qRegenConsts,
                                    bool qFireQuery =true);

    ///
    // Updates assembly instance regions using the boolean map.
    //
    // featList   - in - Reference to the assembly feature list.
    // scPartName - in - Name of the part whose instance sets have to
    //                   be updated.
    // boolMapHld - in - Reference to boolean map holder.
    //

    /* todo
    static void UpdateInstanceRegions( ftrFeatureList  & featList,
                                       const QString & scPartName,
                                       gml_BoolMapHld   & boolMapHld );

    */

    ////////////////////////////////////////////////////////////////////////
    // Dhiraj Nahar
    // Date: May 18, 2007
    // Description: Finds active related instances (both dependent and
    //              independent) to a given instance.
    ////////////////////////////////////////////////////////////////////////
    static bool FindAllActiveRelatedInstances(const ftrFeatureList &iFList,
					      const int iInstId,
					      cowListInt &oRelatedInstIds);

}; // Class asoFUtils


#endif  // #ifdef asoF_utils_h
