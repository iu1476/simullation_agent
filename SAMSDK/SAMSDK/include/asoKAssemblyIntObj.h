/* -*- mode: c++ -*- */
#ifndef asoKAssemblyIntObj_h
#define asoKAssemblyIntObj_h

//
// Begin Local Includes
//
#include <asoKSymConst.h>
#include <bdoTypes.h>
#include <QStringList>
#include <QString>
#include <ftrPrimaryIntObj.h>
#include <ftrPrimaryObjShortcut.h>
#include <gslPoint.h>
#include <gslVector.h>
#include <omuExtendableIntObj.h>
#include <omuVarrayInt.h>
#include <ptoKPartRepository.h>

//
// Forward declarations
//
class asoKAssembly;
class ptsKPartIntObj;
class gmlToolGeometry;
class omuPrimTuple;
class bmeMesh;
class ptoKPart;
class asoFPartInstance;
class gmlGeometricModel;

//
// Class definition
//
class asoKAssemblyIntObj : public ftrPrimaryIntObj
{
    friend class omuExtendableIntObj<asoKAssemblyIntObj>;

public:
    ///
    // Constructs asoKAssemblyIntObj object.
    //
    // primObjSC - Reference to the primary object shortcut.
    // modelName - Name of the model.
    //
    asoKAssemblyIntObj(const ftrPrimaryObjShortcut& primObjSC,
        const QString& modelName);

    ///
    // Destroys asoKAssemblyIntObj object.
    //
    ~asoKAssemblyIntObj();

    ///
    // Gets the assembly short cut object.
    //
    const ftrPrimaryObjShortcut& AssemblyShortcut() const
    {
        return poShortcut;

    } // AssemblyShortcut

    ///
    // Gets the type name of the object.
    //
    static const char* TypeName();

    ///
    // Calls the method on the interface object.
    //
    // path            - Path to the interface object.
    // methodName      - Name of the method to be invoked.
    // args            - Input arguments.
    // deprecatedFound - Flag to look into the deprecated list.
    //
    virtual omuPrimitive* CallMethod(const char* path,
        const char* methodName,
        omuArguments& args)const;

    ///
    // Returns modified command path. WHY ????
    //
    // path       - Original path.
    // methodName - Name of the method.
    // args       - Input arguments to the method.
    //
    virtual QString CommandPath(const QString& path,
        const QString& methodName,
        omuArguments& args) const;

    ///
    // Gets the member with the given name.
    //
    // menName         - Name of the member.
    // deprecatedFound - Flag to look into the deprecated list.
    //
    virtual omuPrimitive* GetMember(const char* memName) const;

    ///
    // Checks if the given method exists.
    //
    // methodName      - Name of the method.
    // deprecatedFound - Flag to look into the deprecated list.
    //
    //
    virtual bool IsMethod(const char* methodName) const;

    ///
    // Returns the member list.
    //
    cowListString MemberList() const;

    ///
    // Returns the method list.
    //
    cowListString MethodList() const;

    ///
    // Interface methods.
    //
    omuPrimitive* PartInstanceCtor(omuArguments& args);
    omuPrimitive* PartFromBooleanMerge(omuArguments& args);
    omuPrimitive* PartFromBooleanCut(omuArguments& args);
    omuPrimitive* PreviewMergeMeshes(omuArguments& args);
    omuPrimitive* InstanceFromBooleanMerge(omuArguments& args);
    omuPrimitive* InstanceFromBooleanCut(omuArguments& args);
    omuPrimitive* RigidBodyPoint(omuArguments& args);
    omuPrimitive* LinearInstancePattern(omuArguments& args);
    omuPrimitive* RadialInstancePattern(omuArguments& args);
    omuPrimitive* ImportEafFile(omuArguments& args);
    omuPrimitive* ImportParasolidFile(omuArguments& args);
    omuPrimitive* ImportCatiaV4File(omuArguments& args);
    omuPrimitive* ImportCatiaV5File(omuArguments& args);
    omuPrimitive* ImportIdeasFile(omuArguments& args);
    omuPrimitive* ImportProEFile(omuArguments& args);
    omuPrimitive* ImportEnfFile(omuArguments& args);
    omuPrimitive* SetTolerance(omuArguments& args);
    omuPrimitive* WriteAcisFile(omuArguments& args);
    omuPrimitive* WriteIgesFile(omuArguments& args);
    omuPrimitive* WriteVdaFile(omuArguments& args);
    omuPrimitive* UpdateMeshTimeStamps();
    omuPrimitive* SetOutOfDate(omuArguments& args);
    omuPrimitive* SetValues(omuArguments& args);
    omuPrimitive* SetLightweight(omuArguments& args);
    omuPrimitive* SetHeavyweight(omuArguments& args);
    omuPrimitive* SetStartMeshLabels(omuArguments& args);
    omuPrimitive* InterestingPoint(omuArguments& args);
    omuPrimitive* Lock(omuArguments& args);
    omuPrimitive* UnLock(omuArguments& args);
    omuPrimitive* IsLocked(omuArguments& args);
    omuPrimitive* SetDatabaseLock(omuArguments& args);
    omuPrimitive* Translate(omuArguments& args);
    omuPrimitive* Rotate(omuArguments& args);
    omuPrimitive* FindContactPairs(omuArguments& args);
    omuPrimitive* GetDefaultContactTolerance(omuArguments& args);
    omuPrimitive* ComputeVolumeFraction(omuArguments& args);
    omuPrimitive* WriteCADParameters(omuArguments& args);
    omuPrimitive* ExcludeFromSimulation(omuArguments& args);
    omuPrimitive* UnlinkInstances(omuArguments& args);
    omuPrimitive* GetFacesAndVerticesOfAttachmentLines(omuArguments& args);

    // initially this function is planned putting in ptsK_GeometryFragment, 
    // it's moved here as it will need to access asoK functions
    omuPrimitive* DiscreteAttachmentLines(omuArguments&);


    ///
    // Interface members.
    //
    omuPrimitive* GetParti(void);
    omuPrimitive* GetRefPoint(void);
    omuPrimitive* GetEdge(void);
    omuPrimitive* GetElement(void);
    omuPrimitive* GetVertex(void);
    omuPrimitive* GetNode(void);
    omuPrimitive* GetModelName(void);
    omuPrimitive* IsOutOfDate(void);
    omuPrimitive* GetRegenerateConstraintsTogether(void);

    ///
    // Creates a copy of the interface object.
    //
    virtual omuPrimitive* Copy() const;

private:

    ///
    // Creates a new part.
    //
    // body        - Pointer to the tool body.
    // partName    - Name of the part.
    // description - Description of the part.
    // theory      - Theory associated with the part.
    //

    /* todo
    ptsKPartIntObj* CreatePart( gmlToolGeometry * body,
                                 const QString & partName,
                                 const QString & featureDesc,
                                 bdo_Theory         theory );
                                 */
                                 ///
                                 // Creates a new mesh part.
                                 //
                                 // mesh        - Pointer to the mesh.
                                 // partName    - Name of the part.
                                 // description - Description of the part.
                                 // theory      - Theory associated with the part.
                                 //

    ptoKPart* CreatePart(bmeMesh* mesh,
        const QString& partName,
        const QString& featureDesc,
        bdoTheory theory);


    ///
    // Creates part inteface object.
    //
    // part     - Pointer to the part object.
    // partName - Name of the part.
    //
    ptsKPartIntObj* CreatePartIntObj(ptoKPart* part, const QString& partName);

    ///
    // Reads vector from the given arguments.
    //
    // args - Argument containing the tuple.
    // name - Name of the tuple.
    //

    gslVector ReadVector(omuArguments& args, const QString& name);


    ///
    // Reads a point from the given arguments.
    //
    // args - Argument containing the tuple.
    // name - Name of the tuple.
    //
    gslPoint ReadPoint(omuArguments& args, const QString& name);
    ///
    // Fetches the assembly object.
    //
    const asoKAssembly& FetchAssembly() const;

    ///
    // Fetches the non const assembly object.
    //
    asoKAssembly& FetchNonConstAssembly();

    ///
    // Checks if the boolean cut is successfull, partial cut and whether
    // cut modified the geometry.
    //
    // baseGM              - Base geometric model on which cut is made.
    // instanceNames       - Instances involved in the cut operation.
    // resultantBody       - Resultant body from the cut.
    // nonSubtractedBodies - Array of non-subtracted bodies from the boolean
    //                       operation.
    // attempt             - Number of attempts made.
    // isSameBody          - Flag to indicate if the resultant body is same
    //                       as the base body.
    //
    /* todo
    void CheckBooleanCutResult(const gml_GeometricModel * baseGM,
                               QStringList             instanceNames,
                               gmlToolGeometry         * resultantBody,
                               omuVarrayInt            & nonSubtractedBodies,
                               int                        attempt,
                               bool                     & isSameBody);
    */
    ///
    // Merge the mesh instances to create a part.
    //
    // instTuple         - in - Tuple of instance interface object.
    // partName          - in - Name of the new part.
    // merging_tol       - in - Merging tolerance value.
    // remove_dup_elems  - in - Flag to remove duplicate elements.
    // merge_nodes_type  - in - Flag to merge node types.
    //
    /* todo
    omuPrimitive * MergeMeshInstances(
                                     omuPrimTuple      & instTuple,
                                     const QString   & partName,
                                     double               merging_tol,
                                     bool                 remove_dup_elems,
                                     asoK_MergeNodesConst merge_nodes_type );
    */
private:
    ///
    // Extensions to the interface object.
    //
    omuExtendableIntObj<asoKAssemblyIntObj> myExtensions;

}; // Class asoKAssemblyIntObj

#endif  // #ifdef asoK_AssemblyIntObj_h