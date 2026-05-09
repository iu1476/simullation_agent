/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: asmK_CommandObj.h
// 
// Description:
//
//    Generates and issues commands on the assembly
//


#ifndef asoKCommandObj_h
#define asoKCommandObj_h

//
// Begin local includes
//
#include <gcuGeomCommandObj.h>
#include <cowListInt.h>
#include <cowListString.h>

//
// Forward Declarations
//
class omuArguments;
class gslPoint;
class gslStLine;
class gslMatrix;
class gslVector;
class gdyHitRecord;
class ftrEvaluatedRep;
class gdyDisplayRep;
class dtfHitRecord;
class asoKAssembly;

//
// Class to create and issue assembly commands.
//
class asoKCommandObj : public gcuGeomCommandObj
{
public:
    ///
    // Constructs asoKCommandObj object.
    //
    asoKCommandObj();

    // Not typically used
    asoKCommandObj(const asoKAssembly* assy, const QString& mName);

    ///
    // Destroys the asok_CommandObj object.
    //
    virtual ~asoKCommandObj();

    virtual bool IsAssembly() const;

    ///
    // Type of Command Object
    //
    virtual bdoType Type() const
    {
        return bdoType_Assembly;

    } // Type

    ///
    // Gets the primay object string.
    //
    virtual QString GetPrimObjString() const;

    ///
    // Initializes temporary variables.
    //
    void InitTempVars(bool write_to_rpy = true);

    ///
    // Converts constraints for the given instance.
    //
    // instName - Name of the instance.
    //
    void ConvertConstraints(const QString& instName);

    ///
    // Create plane to plane parallel constraint.
    //
    // face1 - Pointer to the hit record of Movable planar face.
    // face2 - Pointer to the hit record of fixed planar face.
    //
    void CreatePlnPlnParCon(const gdyHitRecord* face1,
        const gdyHitRecord* face2);

    ///
    // Creates assembly.
    //
    void CreateAssembly(void);

    ///
    // Constructs creation of datum coordinate system command.
    //
    // partName - Part to be used for querying space.
    //
    // Return command string to create the datum coordinate system. Empty
    // string if the feature is already created. The first feature is always
    // datum coordinate system in assembly.
    //
    QString ConstructCreateDatumCsysCmd(const QString& partName) const;

    ///
    // Creates a part instance.
    //
    // partName    - Name of the part.
    // instName    - Name of the instance.
    // autoOffset  - Auto offset flag. If "true" the instance will be
    //               automatically offset from other instances.
    // lightWeight - If "true" the instance will be instanced as dependent,
    //               otherwise instanced as independent.
    //
    void CreatePartInstance(const QString& partName,
        const QString& instName,
        bool               autoOffset = false,
        bool               lightweight = false);

    ///
    // Creates a part instance.
    //
    // partName    - Name of the part.
    // instName    - Name of the instance.
    // matrix      - Instance transformation. 
    // lightWeight - If "true" the instance will be instanced as dependent,
    //               otherwise instanced as independent.
    //
    void CreatePartInstance(const QString& partName,
        const QString& instName,
        const gslMatrix& matrix,
        bool               lightweight = true);

    ///
    // Constructs part instance create command.
    //
    // cmdString   - Command string to be returned.
    // partName    - Name of the part.
    // instName    - Name of the instance.
    // autoOffset  - Auto offset flag. If "true" the instance will be
    //               automatically offset from other instances.
    // lightWeight - If "true" the instance will be instanced as dependent,
    //               otherwise instanced as independent.
    //
    void ConstructCreatePartInstanceCmd(
        QString& cmdString,
        const QString& partName,
        const QString& instName,
        bool               autoOffset = false,
        bool               lightweight = false);

    ///
    // Constructs part instance create command.
    //
    // cmdString   - Command string to be returned.
    // partName    - Name of the part.
    // instName    - Name of the instance.
    // matrix      - Instance transformation. 
    // autoOffset  - Auto offset flag. If "true" the instance will be
    //               automatically offset from other instances.
    // lightWeight - If "true" the instance will be instanced as dependent,
    //               otherwise instanced as independent.
    //
    void ConstructCreatePartInstanceCmd(
        QString& cmdString,
        const QString& partName,
        const QString& instName,
        const gslMatrix& matrix,
        bool               autoOffset = false,
        bool               lightweight = false);

    ///
    // Creates linear instance pattern.
    //
    // instNames - List of instance names.
    // dir1      - First direction vector.
    // dir2      - Second direction vector.
    // number1   - Number of instances in the first direction.
    // number2   - Number of instances in the second direction.
    // spacing1  - Spacing in the first direction.
    // spacing2  - Spacing in the second direction.
    //
    void CreateLinearInstancePattern(const cowListString& instNames,
        const gslVector& dir1,
        const gslVector& dir2,
        int                    number1,
        int                    number2,
        double                 spacing1,
        double                 spacing2);

    ///
    // Creates radial instance pattern.
    //
    // instNames - List of instance names.
    // axis      - Axis of rotation.
    // number    - Number of instances.
    // angle     - Angle spacing between each instance.
    //
    void CreateRadialInstancePattern(const cowListString& instNames,
        const gslStLine& axis,
        int                    number,
        double                 angle);

    ///
    // Replaces an instance with the given part.
    //
    // partName          - Name of the part.
    // instName          - Name of the instance to be replaced with the
    //                     given part.
    // apply_constraints - Flag to indicate if constraints need to be
    //                     applied for the replaced instance.
    //
    void ReplaceInstance(const QString& partName,
        const QString& instName,
        bool               apply_constraints);

    ///
    // Suppresses the given instance.
    //
    // instName - Name of the instance.
    //
    void SuppressInstance(const QString& instName);

    ///
    // Resumes the given instance.
    //
    // instName - Name of the instance.
    //
    void ResumeInstance(const QString& instName);

    ///
    // Deletes the part instance.
    //
    // instName - Name of the instance.
    //
    void DeletePartInstance(const QString& instName);

    ///
    // Deletes the part.
    //
    // partName - Name of the part.
    //
    void DeletePart(const QString& partName);

    ///
    // Translates the given instance.
    //
    // instName - Name of the instance.
    // dir      - Direction to translate the instance.
    //
    void Translate(const QString& instName,
        const gslVector& dir);

    ///
    // Constructs the translate instance command.
    //
    // cmdString - Command string to be returned.
    // instName  - Name of the instance.
    // dir       - Direction to translate the instance.
    //
    void ConstructTranslateCmd(QString& cmdString,
        const QString& instName,
        const gslVector& dir);

    ///
    // Constructs the translate instance command.
    //
    // cmdString - Command string to be returned.
    // instNames - List of instance names.
    // dir       - Direction to translate the instance.
    //
    QString ConstructTranslateCmd(const cowListString& instNames,
        const gslVector& dir);

    ///
    // Rotates the given instance about an axis.
    //
    // instName - Name of the instance.
    // center   - Center of rotation.
    // axis     - Axis of rotation.
    // theta    - Angle of rotation.
    //
    void RotateAboutAxis(const QString& instName,
        const gslPoint& center,
        const gslVector& axis,
        double             theta);

    ///
    // Constructs rotate instance command.
    //
    // cmdString - Command string to be returned.
    // instName  - Name of the instance.
    // center    - Center of rotation.
    // axis      - Axis of rotation.
    // theta     - Angle of rotation.
    //
    void ConstructRotateAboutAxisCmd(QString& cmdString,
        const QString& instName,
        const gslPoint& center,
        const gslVector& axis,
        double             theta);
    ///
    // Constructs rotate instance command.
    //
    // cmdString - Command string to be returned.
    // instNames - List of instance names.
    // center    - Center of rotation.
    // axis      - Axis of rotation.
    // theta     - Angle of rotation.
    //
    QString ConstructRotateCmd(const cowListString& instNames,
        const gslPoint& center,
        const gslVector& axis,
        double                 theta);

    ///
    // Creates parallel face to face constraint.
    //
    // instName   - Not used.
    // displayRep - Pointer to the display representation.
    // faceRec1   - Pointer to the fixed planar face hit record.
    // faceRec2   - Pointer to the movable planar face hit record.
    // flip       - Flag to flip the direction.
    //
    void ParallelFace(const QString& instName,
        const gdyDisplayRep* displayRep,
        const gdyHitRecord* faceRec1,
        const gdyHitRecord* faceRec2,
        bool                   flip);

    ///
    // Aligns to faces with specified clearance.
    //
    // instName   - Not used.
    // displayRep - Pointer to the display representation.
    // faceRec1   - Pointer to the fixed planar face hit record.
    // faceRec2   - Pointer to the movable planar face hit record.
    // flip       - Flag to flip the direction.
    // clearance  - Clearance between two faces.
    //
    void AlignFace(const QString& instName,
        const gdyDisplayRep* displayRep,
        const gdyHitRecord* faceRec1,
        const gdyHitRecord* faceRec2,
        bool                   flip,
        double                 clearance);

    ///
    // Creates parallel edge constraint.
    //
    // instName   - Not used.
    // displayRep - Pointer to the display representation.
    // edgeRec1   - Pointer to the fixed planar edge hit record.
    // edgeRec2   - Pointer to the movable planar edge hit record.
    // flip       - Flag to flip the direction.
    //
    void ParallelEdge(const QString& instName,
        const gdyDisplayRep* displayRep,
        const gdyHitRecord* edgeRec1,
        const gdyHitRecord* edgeRec2,
        bool                   flip);

    ///
    // Aligns two edges with specified clearance.
    //
    // instName     - Not used.
    // displayRep   - Pointer to the display representation.
    // edgeRec1     - Pointer to the fixed planar edge hit record.
    // edgeRec2     - Pointer to the movable planar edge hit record.
    // flip         - Flag to flip the direction.
    // putClearance - Flag to indicate if clearance is to be applied.
    // clearance    - Clearance between two edges.
    //
    void AlignEdge(const QString& instName,
        const gdyDisplayRep* displayRep,
        const gdyHitRecord* edgeRec1,
        const gdyHitRecord* edgeRec2,
        bool                   flip,
        bool                   putClearance,
        double                 clearance);

    ///
    // Create coaxial constraint.
    //
    // instName   - Not used.
    // displayRep - Pointer to the display representation.
    // faceRec1   - Pointer to the fixed cylindrical face hit record.
    // faceRec2   - Pointer to the movable cylindrical face hit record.
    // flip       - Flag to flip the direction.
    //
    void Coaxial(const QString& instName,
        const gdyDisplayRep* displayRep,
        const gdyHitRecord* faceRec1,
        const gdyHitRecord* faceRec2,
        bool                   flip);

    ///
    // Creates parallel coordinate system constraint.
    //
    // instName   - Not used.
    // displayRep - Pointer to the display representation.
    // csysRec1   - Pointer to the fixed coordinate system hit record.
    // csysRec2   - Pointer to the movable coordinate system hit record.
    //
    void ParallelCsys(const QString& instName,
        const gdyDisplayRep* displayRep,
        const dtfHitRecord* csysRec1,
        const dtfHitRecord* csysRec2);

    ///
    // Creates coincident point constraint.
    //
    // instName   - Not used.
    // displayRep - Pointer to the display representation.
    // csysRec1   - Pointer to the fixed point record.
    // csysRec2   - Pointer to the movable point hit record.
    //
    void CoincidentPoint(const QString& instName,
        const gdyDisplayRep* displayRep,
        const gdyHitRecord* pointRec1,
        const gdyHitRecord* pointRec2);

    ///
    // Creates translate to command using the faces.
    //
    // scMvInstName - Name of the movable instance name.
    // displayRep   - Pointer to the display representation.
    // numHitRec1   - Number of fixed hit records.
    // hitRec1      - Array of fixed hit records of face/edge entities.
    // numHitRec2   - Number of movable hit records.
    // hitRec2      - Array of movable hit records of face/edge entities.
    // dir          - Direction vector.
    // offset       - Offset distance.
    // transVec     - Translation vector. Solution from the preview option.
    //
    void TranslateTo(const QString& scMvInstName,
        const gdyDisplayRep* displayRep,
        int                     numHitRec1,
        const gdyHitRecord** hitRec1,
        int                     numHitRec2,
        const gdyHitRecord** hitRec2,
        const gslVector& dir,
        double                  offset,
        const gslVector& transVec);

    ///
    // Outputs the position of the instance to the list region.
    //
    // instName - Name of the instance.
    //
    void GetPosition(const QString& instName);

    ///
    // Queries the distance between two entities.
    //
    // evalRep    - Pointer to the evaluated representation.
    // displayRep - Pointer to the display representation.
    // hit1       - Pointer to the hit record of first entity.
    // hit2       - Pointer to the hit record of second entity.
    //
    void QueryDistance(const ftrEvaluatedRep* evalRep,
        gdyDisplayRep* displayRep,
        gdyHitRecord* hit1,
        gdyHitRecord* hit2);

    ///
    // Regenerates the assembly if needed.
    //
    void RegenerateAssemblyIfNeeded();

    ///
    // Suppresses the given list of features.
    //
    // features - List of features to be suppressed.
    //
    void Suppress(const cowListInt& features);

    ///
    // Creates instance by merging given instances.
    //
    // partName          - Name of the new part.
    // instNames         - List of instances to be merged.
    // keepIntersections - Keep the intersections in the boolean.
    // iInstanceOpt      - Original instance option.
    //                     (0 - Suppress, 1 - Delete, 2 - Leave)
    // createAsmFeature  - Flag to create assembly merge feature.
    //
    void InstanceFromBooleanMerge(
        const QString& partName,
        const cowListString& instNames,
        bool                           keepIntersections,
        int                            iInstanceOpt = 0,
        bool                           createAsmFeature = false);

    ///
    // Creates a new instance by performing cut operation.
    //
    // partName         - Name of the part.
    // cutInstName      - Name of the instance to be cut.
    // instNames        - List of instances to be used for cutting.
    // iInstanceOpt     - Original instance option.
    //                    (0 - Suppress, 1 - Delete, 2 - Leave)
    // createAsmFeature - Flag to create assembly merge feature.
    //
    void InstanceFromBooleanCut(
        const QString& partName,
        const QString& cutInstName,
        const cowListString& instNames,
        int                            iInstanceOpt = 0,
        bool                           createAsmFeature = false);

    ///
    // Merges all the mesh instances.
    //
    // partName              - Name of the part.
    // instNames             - List of instances to be merged.
    // merging_tol           - Merging tolerance.
    // remove_duplicate_elem - Flag to remove duplicate elements.
    // mergeNodesType        - Flat to merge nodes type.
    // new_inst_name         - Name of the new instance to be created.
    // iInstanceOpt          - Original instance option.
    //
    void InstanceFromBooleanMergeMesh(
        const QString& partName,
        const cowListString& instNames,
        double                         merging_tol,
        bool                           remove_duplicate_elem,
        int                            mergeNodesType,
        QString& new_inst_name,
        int                            iInstanceOpt = 0);

    ///
    // Preview meshes of merged instances.
    //
    // instNames             - List of instances to be merged.
    // mergint_tol           -
    // remove_duplicate_elem - 
    // merge_bndr_only       -
    //
    void PreviewMergeMeshes(
        const cowListString& instNames,
        double                        merging_tol,
        bool                          remove_duplicate_elem,
        bool                          merge_bndr_only);

    ///
    // Set flag to indicate that constraints have to be regnerated together.
    //
    // tf - True to regenerate constraints together, false otherwise.
    //
    void SetRegenerateConstraintsTogether(bool tf);

    ///
    // Sets the given instances as light weight i.e, dependent instances.
    //
    // instNames - List of instance names.
    //
    void SetLightweight(const cowListString& instNames);

    ///
    // Sets the given instances as heavy weight i.e, independent instances.
    //
    // instNames - List of instance names.
    //
    void SetHeavyweight(const cowListString& instNames);

    void UnlinkInstances(const cowListString& instNames);

    void ExcludeFromSimulation(const cowListString& instNames, bool tf);

    ///
    // Gets the part instance name.
    //
    // instId - Id of the instance.
    //
    // Return name of the instance.
    //
    QString GetPartInstName(uint instId) const;

private:
    ///
    // Copy constructor with no definition.
    //
    asoKCommandObj(const asoKCommandObj&);
    ///
    // Assignment operator.
    //
    asoKCommandObj& operator=(const asoKCommandObj&);

    ///
    // Equality operator.
    //
    bool operator==(const asoKCommandObj&) const;

    ///
    // Not equal operator.
    //
    bool operator!=(const asoKCommandObj&) const;

    ///
    // Creates TranslateTo or old Contact command using the faces.
    //
    // scMvInstName - Name of the movable instance name.
    // displayRep   - Pointer to the display representation.
    // numHitRec1   - Number of fixed hit records.
    // hitRec1      - Array of fixed hit records of face/edge entities.
    // numHitRec2   - Number of movable hit records.
    // hitRec2      - Array of movable hit records of face/edge entities.
    // dir          - Direction vector.
    // offset       - Offset distance.
    // transVec     - Translation vector. Solution from the preview option.
    // cmdName      - Name of the command.
    //
    void CreateTranslateToCmd(const QString& scMvInstName,
        const gdyDisplayRep* displayRep,
        int                     numHitRec1,
        const gdyHitRecord** hitRec1,
        int                     numHitRec2,
        const gdyHitRecord** hitRec2,
        const gslVector& dir,
        double                  offset,
        const gslVector& transVec,
        const QString& cmdName);

    QString GetCommandDeliveryCurrentModel() const;
    QString m_modelName; // 608, 76; 616, 77
    const asoKAssembly* GetAssembly() const;
    const asoKAssembly* m_assembly; // 624, 78

}; // Class asoKCommandObj

#endif  // #ifdef asoKCommandObj_h