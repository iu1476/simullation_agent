/* -*- mode: c++ -*- */
#ifndef rgnKCommandObj_h
#define rgnKCommandObj_h

//
// Includes
//


//
// Begin local includes 
//
#include <brpHitRecord.h>
#include <cowListString.h>
#include <cowListInt.h>
#include <cowMapInt2ListInt.h>
#include <QString>
#include <gcuGeomCommandObj.h>
#include <gcuPositionArray.h>
#include <gdyBitVecCompHit.h>
#include <gdyCompositeHit.h>
#include <gdyTypes.h>
#include <omiBlkBitVect.h>
#include <rgnCSetType.h>
#include <rgnKMapInt2ListTuple.h>

//
// Forward Declarations
//
class gdyDisplayRep;
class gdyCompositeHitSet;
class omuArguments;
class ftrPrimaryObject;

//
// Class definition
//
class rgnKCommandObj : public gcuGeomCommandObj
{

public:
    enum rgnKSeqType 
    { 
        rgnK_NODE_SEQ, 
        rgnK_ELEM_SEQ, 
        rgnK_MESH_SURF_SEQ
    };

public:

    ///
    // Constructs rgnKCommandObj object.
    //
    rgnKCommandObj();

    // Not typically used
    rgnKCommandObj(const ftrPrimaryObject*);

    ///
    // Destroys the rgnKCommandObj object.
    //
    virtual ~rgnKCommandObj();

    ///
    // Creates a set by processing the given data.
    //
    // name           - Name of the set.
    // pickHitSet     - Composite hit set containing picked entities.
    // excludedHitSet - Excluded hit set.
    //
    void Set(const QString& name,
        const gdyCompositeHitSet* pickedHitSet,
        const gdyCompositeHitSet* excludedHitSet = 0,
        const gcuGeomCommandObj* cmdObj= 0);



	void rgnKCommandObj::Set(
		const QString& name,
		const QString& nodeLabel,
		const QString& elemLabel,
		const gcuGeomCommandObj* cmdObj,
		int setType);
    ///
    // Creates a surface by processing the given data.
    //
    // name       - Name of the surface.
    // pickHitSet - Composite hit set containing picked entities.
    //
    void Surface(const QString& name, const gdyCompositeHitSet* pickedHitSet);

    ///
    // Creates a element set by processing the given data.
    //
    // name       - Name of the surface.
    // pickHitSet - Composite hit set containing picked entities.
    //
    void ElementSet(const QString& name, const gdyCompositeHitSet* pickedHitSet);

    ///
    // Creates a node set by processing the given data.
    //
    // name       - Name of the surface.
    // pickHitSet - Composite hit set containing picked entities.
    //
    void NodeSet(const QString& name, const gdyCompositeHitSet* pickedHitSet);

    ///
    // Creates a geometry set by processing the given data.
    //
    // name       - Name of the surface.
    // pickHitSet - Composite hit set containing picked entities.
    //
    void GeometrySet(const QString& name,
        const gdyCompositeHitSet* pickedHitSet);

    ///
    // Creates a mesh surface by processing the given data.
    //
    // name       - Name of the surface.
    // pickHitSet - Composite hit set containing picked entities.
    //
    void MeshSurface(const QString& name,
        const gdyCompositeHitSet* pickedHitSet);




    ///
    // Creates a geometry surface by processing the given data.
    //
    // name       - Name of the surface.
    // pickHitSet - Composite hit set containing picked entities.
    //
    void GeomSurface(const QString& name,
        const gdyCompositeHitSet* pickedHitSet);

    ///
    // Create an empty set.  Don't ask why.
    //
    void EmptySet(const QString& name,
        gdyCompHitType typ);

	const omiBlkBitVect* GetBitVector(const gdyCompositeHit* pickedHitSet);
    ///
    // Gets the edge command strings.
    //
    // hits      - Array of pointers to hits.
    // nHit      - Number of hits.
    // cmdObj    - Reference to the command object.
    // tmpCmdStr - Temporary command string.
    // cmdStr    - Command string.
    //
    void GetEdgeCommandStrings(const brpHitRecord** hits,
        int                         nHit,
        const gcuGeomCommandObj& cmdObj,
        QString& tmpCmdStr,
        QString& cmdStr);

    ///
    // Gets the region command strings.
    //
    // hits      - Array of pointers to hits.
    // nHit      - Number of hits.
    // cmdObj    - Reference to the command object.
    // tmpCmdStr - Temporary command string.
    // cmdStr    - Command string.
    //
    void GetRegionCommandStrings(const brpHitRecord** hits,
        int                         nHit,
        const gcuGeomCommandObj& cmdObj,
        QString& tmpCmdStr,
        QString& cmdStr);

    ///
    // Creates temporary geometric command string.
    //
    // cmdObj  - Reference to the command object.
    // hits    - Array of pointers to hits.
    // nHit    - Number of hits.
    // keyWord - Key word.
    //
    QString CreateTempGCString(const gcuGeomCommandObj& cmdObj,
        const brpHitRecord** hits,
        int                         nHit,
        const QString& keyWord);


    ///
    // Creates sequence command.
    //
    // hits    - Array of pointers to hits.
    // nHit    - Number of hits.
    // dispRep - Pointer to the display rep.
    // eRep    - Reference to the evaluated rep.
    // type    - Component type.
    // seqName - Sequence name.
    // varName - Variable name.
    //
    QString CreateSequenceCmd(const brpHitRecord** hits,
        int                        nHit,
        const gdyDisplayRep* dispRep,
        const ftrEvaluatedRep& erep,
        brpHitRecord::brpCType   type,
        const QString& seqName,
        const QString& varName);
    ///
    // Create set sequences from the given data.
    //
    // pickedHitSet   - Composite hits containing picked entities.
    // cmdObj         - Command object.
    // cmd1           - First command.
    // cmd2           - Second command.
    // qReinforcement - Flag to process reinforcements.   
    // exclusionZone  - Flag to process exclusion zones.
    // lhsOfCmd2      - Flag to process lhs of second command.
    //
    void CreateSetSequences(const gdyCompositeHitSet* pickedHitSet,
        const gcuGeomCommandObj& cmdObj,
        QString& cmd1,
        QString& cmd2,
        bool                        qReinforcement = true,
        bool                        exclusionZone = false,
        bool                        lhsOfCmd2 = true);


	void CreateSetSequences(
		const QString& nodeLabel,
		const QString& elemLabel,
		const gcuGeomCommandObj& cmdObj,
		QString& cmd1,
		QString& cmd2,
		bool qReinforcement,
		bool exclusionZone,
		bool lhsOfCmd2,
		int setType
	);

    void CreateSetSequencePerHit(const gdyCompositeHitSet* ipHitSet,
        const gcuGeomCommandObj& cmdObj,
        QString& iSeqName);

    bool CreateReinfSequence(const gdyCompositeHitSet* pickedHitSet,
        const gcuGeomCommandObj& cmdObj,
        QString& cmd1,
        QString& cmd2,
        bool                        lhsOfCmd2 = true);


    ///
    // Creates surface sequence command.
    //
    // pickedHitSet - Composite hit sets containing picked entities.
    // cmdObj       - Command object.
    // cmd1         - First command string.
    // cmd2         - Second command string.
    //
    void CreateSurfaceSequences(const gdyCompositeHitSet* pickedHitSet,
        const gcuGeomCommandObj& cmdObj,
        QString& cmd1,
        QString& cmd2);



    ///
    // Creates mesh sequence.
    //
    // pickedHitSet   - Composite hits containing picked entities.
    // seqType        - Sequence type.
    // cmdObj         - Command object.
    // cmd1           - First command.
    // cmd2           - Second command.
    // sendCmd        - Flag to inform if the command is to be sent.
    //
    QString CreateMeshSequence(const gdyCompositeHitSet* pickedHitSet,
        rgnCSetType                 seqType,
        const gcuGeomCommandObj& cmdObj,
        QString& cmd1,
        QString& cmd2,
        bool                         sendCmd = true);

    ///
    // Creates set based region.
    //
    // pickedHitSet   - Composite hits containing picked entities.
    // exclusionSet   - Composite hits containing exclusion hit set.
    // cmdObj         - Command object.
    // cmd1           - First command.
    // cmd2           - Second command.
    //
    void CreateSetBasedRegion(const gdyCompositeHitSet* pickedHitSet,
        const gdyCompositeHitSet* exclusionSet,
        const gcuGeomCommandObj& cmdObj,
        const QString& setName,
        QString& cmd1,
        QString& cmd2);

    ///
    // Creates surface based region.
    //
    // pickedHitSet   - Composite hits containing picked entities.
    // cmdObj         - Command object.
    // cmd1           - First command.
    // cmd2           - Second command.
    //
    void CreateSurfaceBasedRegion(
        const gdyCompositeHitSet* pickedHitSet,
        const gcuGeomCommandObj& cmdObj,
        const QString& surfName,
        QString& cmd1,
        QString& cmd2);

    ///
    // Creates mesh surface tuple command.
    //
    // pickedHitSet   - Composite hits containing picked entities.
    // cmdObj         - Command object.
    // cmd1           - First command.
    // cmd2           - Second command.
    // sendCmd        - Flag to inform if the command is to be sent.
    //
    QString CreateMeshSurfTuple(const gdyCompositeHitSet* pickedHitSet,
        const gcuGeomCommandObj& cmdObj,
        QString& cmd1,
        QString& cmd2,
        bool                        sendCmd = true);

    ///
    // Creates member string
    //
    // cmdObj   - Command object.
    // lhsVar   - Left hand side variable.
    // rhsVar   - Right hand side variable.
    // instId   - Instance identifier.
    //
    QString CreateMemberCmdString(const gcuGeomCommandObj& cmdObj,
        const QString& lhsVar,
        const QString& rhsVar,
        uint                       instId);

    ///
    // Creates geometry sequence command.
    //
    // pickedHitSet   - Composite hits containing picked entities.
    // cmdObj         - Command object.
    // dispRep        - Pointer to the display rep.
    // cmd1           - First command.
    // cmd2           - Second command.
    // sendCmd        - Flag to inform if the command is to be sent.
    // qReinforcement - Flag to process the reinforcements.
    //
    QString CreateGeometrySequences(
        const gdyCompositeHitSet* pickedHitSet,
        const gcuGeomCommandObj& cmdObj,
        const gdyDisplayRep* dispRep,
        QString& cmd1,
        QString& cmd2,
        bool                        sendCmd = true,
        bool                        qReinforcement = true);

	///
// Intializes mesh map.
//
	void InitializeMeshMap(cowMapInt2ListInt& map) const;

	///
// Converts face/edge hits into element hits with correct surface type.
//
// pickedHitSet     - Composite hits containing picked entities.
//
	gdyCompositeHitSet ConvertMeshSurfaceHits(
		const gdyCompositeHitSet* pickedHitSet);

	///
 // Creates element keyword.
 //
 // surfType - Surface type.
 //
	const QString& MakeElementKeyword(gdySurfType surfType) const;

private:
    ///
    // Copy constructor.
    //
    rgnKCommandObj(const rgnKCommandObj&);
    ///
    // Assignment operator
    //
    rgnKCommandObj& operator=(const rgnKCommandObj&);

    ///
    // Equal operator.
    //
    bool operator==(const rgnKCommandObj&) const;

    ///
    // Not Equal operator.
    //
    bool operator!=(const rgnKCommandObj&) const;



private:
 

    ///
    // Creates face keyword.
    //
    // surfType - Surface type.
    //
    const QString& MakeFaceKeyword(gdySurfType surfType) const;

    ///
    // Creates edge keyword.
    //
    // surfType - Surface type.
    //
    const QString& MakeEdgeKeyword(gdySurfType surfType) const;

    ///
    // Finds the surface type based on the hit context.
    //
    // context  - Reference to the hit context.
    // entityId - Entity identifier. 
    //
    gdySurfType FindSurfaceType(const gdyCompositeHitCTX& context,
        uint                        entityId) const;

    ///
    // Checks if the initialization string needs to be added to commands
    // or is it already initialized.
    //
    // initStr - String to be checked.
    // cmds    - Command strings.
    //
    bool IsStringAlreadyInitialized(const QString& initStr,
        const QString& cmds) const;

    ///
    // Gets the client command object.
    //
    bool SetClientCmdObj(const gcuGeomCommandObj* cmdObj);
    bool GetClientCmdObj();

    ///
    // Sends the command for processing.
    //
    void SendCommand(const QString& cmdName,
        omuArguments& args) const;

    ///
    // Creates geometry surface sub string from the given data.
    //
    // sideNames  - List of sided names.
    // identifier - ???? 
    //
    QString CreateGeomSurfaceSubString(const cowListString& sideNames,
        const QString& identifier);

    ///
    // Creates sequence string.
    //
    // entityIds - List of entity ids.
    // seqName   - Name of the sequence.
    // varName   - Name of the variable.
    //
    QString CreateSequence(const cowListInt& entityIds,
        const QString& seqName,
        const QString& varName)const;

    ///
    // Creates sequence string in mask.
    //
    // entityIds - List of entity ids.
    // seqName   - Name of the sequence.
    // varName   - Name of the variable.
    //
    QString CreateSequenceInMask(const cowListInt& entityIds,
        const QString& seqName,
        const QString& varName)const;

    ///
    // Creates sequence string.
    //
    // entityIds - List of entity ids.
    // seqName   - Name of the sequence.
    // varName   - Name of the variable.
    // idOffset  - Id offset.
    //
    QString CreateSequence(const omiBlkBitVect& entityIds,
        const QString& seqName,
        const QString& varName,
        int                    idOffset = 0) const;

    ///
    // Creates sequence string in mask.
    //
    // entityIds - List of entity ids.
    // seqName   - Name of the sequence.
    // varName   - Name of the variable.
    // idOffset  - Id offset.
    //
    QString CreateSequenceInMask(
        const omiBlkBitVect& entityIds,
        const QString& seqName,
        const QString& varName,
        int                    idOffset = 0) const;
	QString CreateSequenceinLabel(
		const QString & label,
		const QString& seqName,
		const QString& varName,
		int                    idOffset = 0) const;

	

    ///
    // Creates tuple string.
    //
    // entityIds - List of entity ids.
    // seqName   - Name of the sequence.
    // varName   - Name of the variable.
    //
    QString CreateTuple(const cowListInt& entityIds,
        const QString& seqName,
        const QString& varName)const;

    ///
    // Creates tuple string
    //
    // entityIds - List of entity ids.
    // seqName   - Name of the sequence.
    // varName   - Name of the variable.
    // idOffset  - Id offset.
    //
    QString CreateTuple(const omiBlkBitVect& entityIds,
        const QString& seqName,
        const QString& varName,
        int                    idOffset = 0) const;

    ///
    // Create sequence and variables.
    //
    // varName   - Name of the variable.
    // instIdx   - Instance index.
    // sideIds   - Sided ids.
    // sideStr   - Sided strings.
    // nInstSide - Number of instance side.
    //
    QString CreateSeqAndVars(const QString& varName,
        int                        instIdx,
        const cowListInt& sideIds,
        cowListString& sideStr,
        int                        nInstSide) const;

    ///
    // Create sequence and variables.
    //
    // varName   - Name of the variable.
    // instIdx   - Instance index.
    // sidePos   - Sided ids.
    // sideStr   - Sided strings.
    // nInstSide - Number of instance side.
    //
    QString CreateSeqAndVars(const QString& varName,
        int                        instIdx,
        const gcuPositionArray& sidePos,
        cowListString& sideStr,
        int                        nInstSide) const;

    ///
    // Initializes geometry map.
    //
    void InitializeGeomMap(cowMapInt2ListInt& map) const;

    ///
    // Initializes geometry map.
    //
    void InitializeGeomMap(rgnKMapInt21DArrayListTuple& map) const;

 

    ///
    // Returns pointer to the primary object.
    //
    const ftrPrimaryObject* ConstPrimaryObject() const;

    ///
    // Gets number of faces and edges from the hit set.
    //
    // pickedHitSet - Composite hit set containing picked entities.
    // instId       - Instance id associated with the faces and edges.
    // nFace        - Number of faces.
    // nEdge        - Number of edges.
    //
    void GetNumFacesAndEdges(const gdyCompositeHitSet* pickedHitSet,
        int                         instId,
        int& nFace,
        int& nEdge);

    ///
    // Creates entity sequence.
    //
    // entityIds         - List of entity ides.
    // entityPositions   - Array of entity positions.
    // entityInstIds     - List of entity instance ids.
    // entityVar         - Entity variable name.
    // memberName        - Memeber name.
    // entityString      - Entity sequence string.
    // instStr           - Instance string.
    // cmd               - Command string.
    // tupleInsteadOfSeq - Boolean to create tuple or sequence. Used for
    //                     reference points.
    //
    void CreateEntitySequence(
        const cowListInt& entityIds,
        const gcuPositionArray& entityPosArray,
        const cowListInt& entityInstIds,
        const QString& entityVar,
        const QString& memberName,
        const QString& baseVar,
        QString& entityString,
        const QString& instStr,
        QString& cmd,
        bool                       tupleInsteadOfSeq = false);





    ///
    // Creates entity sequence.
    //
    // entityIds         - Vector of entity ides.
    // entityPositions   - Array of entity positions.
    // entityInstIds     - List of entity instance ids.
    // entityVar         - Entity variable name.
    // memberName        - Memeber name.
    // entityString      - Entity sequence string.
    // instStr           - Instance string.
    // cmd               - Command string.
    // tupleInsteadOfSeq - Boolean to create tuple or sequence. Used for
    //                     reference points.
    // idOffset          - Id offset.
    //
    void CreateEntitySequence(
        const omiBlkBitVect& entityIds,
        const gcuPositionArray& entityPosArray,
        const cowListInt& entityInstIds,
        const QString& entityVar,
        const QString& memberName,
        const QString& baseVar,
        QString& entityString,
        const QString& instStr,
        QString& cmd,
        bool                       tupleInsteadOfSeq = false,
        int                        idOffset = 0);

	void CreateEntitySequence(
		const QString & label,
		const cowListInt& entityInstIds,
		const QString& entityVar,
		const QString& memberName,
		const QString& baseVar,
		QString& entityString,
		const QString& instStr,
		QString& cmd,
		bool tupleInsteadOfSeq = false,
		int  idOffset = 0);



    void CreateReinfEntitySequence(
        const omiBlkBitVect& entityIds,
        const gcuPositionArray& entityPosArray,
        int instId,
        const QString& entityVar,
        const QString& memberName,
        const QString& baseVar,
        QString& entityString,
        const QString& instStr,
        const QString& reinfName,
        QString& cmd,
        int idOffset = 0);


    ///
    // Creates exclusion set sequence command.
    //
    // pickedHitSet - Composite hit sets containing picked entities.
    // cmdObj       - Command object.
    // cmd1         - First command string.
    // cmd2         - Second command string.
    //
    void CreateExclusionSetSequences(const gdyCompositeHitSet* pickedHitSet,
        const gcuGeomCommandObj& cmdObj,
        QString& cmd1,
        QString& cmd2);


    ///
    // Gets instance identifiers for geometric/mesh components.
    //
    // pickedHitSet     - Composite hits containing picked entities.
    // vertInstIds      - Instance ids associated with the vertices.
    // edgeInstIds      - Instance ids associated with the edges.
    // faceInstIds      - Instance ids associated with the faces.
    // cellInstIds      - Instance ids associated with the cells.
    // refPtInstIds     - Instance ids associated with the reference points.
    // nodeInstIds      - Instance ids associated with the nodes.
    // elemInstIds      - Instance ids associated with the elements.
    // elemFaceInstIds  - Instance ids associated with the element faces
    // elemEdgeInstIds  - Instance ids associated with the element edges
    // instIds          - All the instance ids.
    // hasReinforcement - Boolean to indicate if there is reinforcement.
    //
    void GetInstanceIds(const gdyCompositeHitSet* pickedHitSet,
        cowListInt& vertInstIds,
        cowListInt& edgeInstIds,
        cowListInt& faceInstIds,
        cowListInt& cellInstIds,
        cowListInt& refPtInstIds,
        cowListInt& nodeInstIds,
        cowListInt& elemInstIds,
        cowListInt& elemFaceInstIds,
        cowListInt& elemEdgeInstIds,
        cowListInt& instIds,
        bool& is_reinforcement)const;



    ///
    // Gets the bit vector from the composite hit.
    //
    // pickedHitSet     - Composite hits containing picked entities.
    //


private:
    ///
    // Pointer to the client command object.
    //
    gcuGeomCommandObj* m_clientCmdObj; // 608, 76

    ///
    // Pointer to the client display representation.
    //
    const gdyDisplayRep* m_clientDisplayRep; // 616, 77

    ///
    // Primary object string.
    //
    QString m_primObjString; // 624, 78; 632, 79

    ///
    // Temporary bit vector.
    //
    gdyBitVecCompHit m_tmpBitVecHit; // 640

    const ftrPrimaryObject* m_primaryObject; // 776, 97
}; // Class rgnKCommandObj

#endif  // #ifdef rgnKCommandObj_h
