/* -*- mode: c++ -*- */
#ifndef gcuGeomCommandObj_h
#define gcuGeomCommandObj_h
//
// Includes
//


// Begin local includes

#include <cowListString.h>
#include <omuTempVariable.h>
#include <omuPrimTuple.h>
#include <omuTableInt.h>
#include <omuVarrayPtr.h>
#include <bdoTypes.h>
#include <gcuPositionArray.h>
#include <gslPoint.h>
#include <gslVector.h>
//
// Forward Declarations
//
class omuArguments;
class gdyHitRecord;
class gdyDisplayRep;
class brpHitRecord;
class dtfHitRecord;
class bmgHitRecord;
class ftrPrimaryObject;
class ftrEvaluatedRep;

//
// Constants
//
#define gcu_CELL_TEMP          1
#define gcu_EDGE_TEMP          2
#define gcu_FACE_TEMP          4
#define gcu_VERTEX_TEMP        8
#define gcu_IP_TEMP            16
#define gcu_DATUM_TEMP         32
#define gcu_ELEMENT_TEMP       64
#define gcu_ELEM_EDGE_TEMP     128
#define gcu_ELEM_FACE_TEMP     256
#define gcu_NODE_TEMP          512
#define gcu_REFPOINT_TEMP      1024

//
// Class definition
//

class gcuGeomCommandObj
{

    static bool _use_index;

public:

    static bool& UseIndex();

    // Constructor, Destructor 
    gcuGeomCommandObj();

    virtual ~gcuGeomCommandObj();

    // Create temporaries
    QString GetTemporaries(int mask);
    QString GetTemporaries() { return GetTemporaries(temp_filter); }
    QString GetTemporariesNoClear();
    QString CreateTemporaries(int mask);
    void CreateTemporaries() { CreateTemporaries(temp_filter); }

    // Add picks to list
    bool PutPick(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        cowListString& tempVars,
        QString name = QString());

    // Add geometry picks to arguments
    void PutGCList(omuArguments& args,
        int num_hits,
        const brpHitRecord** hits,
        const QString& keyword);

    // Add geometry picks to arguments
    bool PutVertex(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        QString name = QString());

    bool GetVertex(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        QString& cmd_var,
        QString name = QString());

    bool PutEdge(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        QString name = QString());

    bool GetEdge(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        QString& cmd_var,
        QString name = QString());

    bool PutFace(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        bool putNormal = false,
        QString name = QString());

    bool GetFace(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        QString& cmd_var,
        bool putNormal = false,
        QString name = QString());

    bool PutCell(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        QString name = QString());

    bool GetCell(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        QString& cmd_var,
        QString name = QString());

    // Add mesh picks to arguments (mesh elements need evaluated rep)
    bool PutNode(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrPrimaryObject&,
        QString name = QString());
    bool PutElemEdge(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrPrimaryObject&,
        QString name = QString());
    bool PutElemFace(omuPrimTuple& args, const
        gdyHitRecord* rec,
        const ftrPrimaryObject&,
        QString name = QString());
    bool PutElement(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrPrimaryObject&,
        QString name = QString());

    // Add IP
    bool PutIP(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        QString name = QString());

    // Add datum picks
    bool PutDatum(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const gdyDisplayRep* rep,
        QString name = QString());

    // Add datum plane
    bool PutDatumPlane(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const gdyDisplayRep* rep,
        QString name = QString());

    // Add datum axis
    bool PutDatumAxis(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const gdyDisplayRep* rep,
        QString name = QString());

    // Add datum csys
    bool PutDatumCsys(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const gdyDisplayRep* rep,
        QString name = QString());

    // Add datum point
    bool PutDatumPoint(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const gdyDisplayRep* rep,
        QString name = QString());

    bool PutRefPoint(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const gdyDisplayRep* rep,
        QString name = QString());

    // Add GC
    bool PutGC(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        QString name = QString());


    bool GetGC(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        QString& cmd_var,
        QString name = QString());

    /// Generic function to put vertex, datum, IP, node or refPt
    bool PutPoint(omuPrimTuple& args,
        const gdyHitRecord* hit,
        const ftrPrimaryObject& po,
        const gdyDisplayRep* drep,
        const QString& name);

    /// Generic function to put geomEdge, datumAxis, or ElemEdge
    bool PutLine(omuArguments& args,
        const gdyHitRecord* hit,
        const QString& name);

    /// Generic function to put geomFace, datumPlane, or ElemFace
    bool PutPlane(omuArguments& args,
        const gdyHitRecord* hit,
        bool planeSide, ///< record plane side info
        const QString& name);


    /// Put a tuple of 3 reals representing the point
    bool PutPoint(omuPrimTuple& args,
        const gslPoint& pnt,
        const QString& name);

    /// Put a tuple of 3 reals representing the vector
    bool PutVector(omuArguments& args,
        const gslVector& vec,
        const QString& name);


    // Add tuples (using the display rep)
    bool PutCellTuple(omuArguments&,
        int,
        const gdyHitRecord**,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* rep,
        QString name = QString());

    bool PutFaceTuple(omuArguments&,
        int,
        const gdyHitRecord**,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* rep,
        bool putNormal = false,
        QString name = QString());

    bool PutEdgeTuple(omuArguments&,
        int,
        const gdyHitRecord**,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* rep,
        QString name = QString());

    bool PutVertexTuple(omuArguments&,
        int,
        const gdyHitRecord**,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* rep,
        QString name = QString());

    bool PutDotTuple(omuArguments&,
        int,
        const gdyHitRecord**,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* rep);

    bool PutElementTuple(omuArguments& args,
        const int* hits,
        const int number_of_elements,
        const int instId,
        const ftrPrimaryObject& po,
        QString name = QString());

    bool PutNodeTuple(omuArguments& args,
        const int* hits,
        const int number_of_nodes,
        const int inst_id,
        const ftrPrimaryObject& po,
        QString name = QString());

    bool PutInstanceTuple(omuArguments& args,
        const cowListString& instanceNames,
        const QString& name);

    // Operators
    gcuGeomCommandObj& operator=(const gcuGeomCommandObj&);
    bool operator==(const gcuGeomCommandObj&) const;
    bool operator!=(const gcuGeomCommandObj&) const;

    // Query the base var
    const omuTempVariable& GetBaseVar() const { return baseVar; }

    // Type of Command Object
    virtual bool IsAssembly() const;
    virtual bdoType Type() const;

    virtual QString GetPartInstName(uint pnum) const;
    virtual QString GetDPartInstName(uint pnum) const;
    virtual QString GetPrimObjString() const;

    void UpdateTempFilterForCell(const gdyHitRecord*);
    void UpdateTempFilterForFace(const gdyHitRecord*);
    void UpdateTempFilterForEdge(const gdyHitRecord*);
    void UpdateTempFilterForPoint(const gdyHitRecord*);

    // filter to decide which temporaries to create
    int temp_filter; // 8, 2


protected:

    omuTempVariable baseVar; // 16

    // Get journal numbers or position from hit record
    bool GetGeomJournalNum(const brpHitRecord*,
        const gdyDisplayRep*,
        int&) const;
    bool GetDatumJournalNum(const dtfHitRecord*,
        const gdyDisplayRep*,
        int&) const;
    bool GetMeshJournalNum(const bmgHitRecord*,
        const ftrPrimaryObject&,
        int&) const;

    omuPrimTuple GetGeomPosition(const brpHitRecord*,
        const ftrEvaluatedRep&,
        bool use_normal = false) const;

    omuArguments GetGeomPosition(const QString& coordKey,
        const brpHitRecord*,
        const ftrEvaluatedRep&,
        const QString& normalKey = QString(),
        bool use_normal = false) const;

    bool GetFaceNormal(const brpHitRecord*,
        const ftrEvaluatedRep&,
        omuPrimTuple&) const;

    QString CreateGeomSequence(
        const gcuPositionArray& pos_tuples,
        const QString& seqName,        // name of sequence to be created
        const QString& varName) const; // name of the variable for geom



private:

    QString InitAssemblyTempVars(  // returns the command variable
        omuTableInt& varTable,     // e.g. cellTable
        omuTempVariable& varName,    // e.g. cellVar
        const char* varString,       // e.g. "cell", "zelement", "pedge"
        QString memberName,          // e.g. "cells", "elemEdges"
        uint instId);

    QString InitAssemblyTempVars(  // returns the command variable
        omuTableInt& varTable,     // e.g. cellTable
        omuTempVariable& varName,    // e.g. cellVar
        const char* varString,       // e.g. "cell", "zelement", "pedge"
        QString memberName,          // e.g. "cells", "elemEdges"
        uint instId, QString&) const;

    // Generic function
    void PutEntity(omuPrimTuple& args,
        omuTableInt&,// e.g. cellTable
        omuTempVariable& varName,    // e.g. cellVar
        const char* varString,  // e.g. "cell","zelement","pedge"
        QString memberName,  // e.g. "cells", "elemEdges"
        uint instId,
        int jnlNum,    // Journal number
        QString name);

    QString GetEntity(omuPrimTuple& args,
        omuTableInt&,// e.g. cellTable
        omuTempVariable& varName,    // e.g. cellVar
        const char* varString,  // e.g. "cell","zelement","pedge"
        QString memberName, // e.g. "cells", "elemEdges"
        uint instId,
        int jnlNum,    // Journal number
        QString name);

    void PutEntity(omuPrimTuple& args,
        omuTableInt&,// e.g. cellTable
        omuTempVariable& varName,    // e.g. cellVar
        const char* varString,  // e.g. "cell","zelement","pedge"
        QString memberName,       // e.g. "cells", "elemEdges"
        uint instId,
        const omuArguments& position,  // position tuple
        QString name);

    QString GetEntity(omuPrimTuple& args,
        omuTableInt&,// e.g. cellTable
        omuTempVariable& varName,    // e.g. cellVar
        const char* varString,  // e.g. "cell","zelement","pedge"
        QString memberName,       // e.g. "cells", "elemEdges"
        uint instId,
        const omuArguments& position,  // position tuple
        QString name);

    bool MakeCell(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        bool get_cmd_string,
        QString& cmd_var,
        QString& name);

    bool MakeFace(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        bool putNormal,
        bool get_cmd_string,
        QString& cmd_var,
        QString& name);

    bool MakeEdge(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        bool get_cmd_string,
        QString& cmd_var,
        QString& name);

    bool MakeVertex(omuPrimTuple& args,
        const gdyHitRecord* rec,
        const ftrEvaluatedRep& erep,
        const gdyDisplayRep* drep,
        bool get_cmd_string,
        QString& cmd_var,
        QString& name);

    void MakeTemporaries(int mask, QString& cmd_var);
    QString GetTemporaryString(int mask);


    // All the strings...
    omuTempVariable faceVar; // 32
    omuTempVariable edgeVar; // 48
    omuTempVariable vertVar; // 64
    omuTempVariable cellVar; // 80

    omuTempVariable ipVar; // 96
    omuTempVariable dtmVar; // 112
    omuTempVariable refPointVar; // 128

    omuTempVariable elemFaceVar; // 144
    omuTempVariable elemEdgeVar; // 160
    omuTempVariable nodeVar; // 176
    omuTempVariable elementVar; // 192

    // Maps
    omuTableInt cellTable;  // 208 pagenum --> index
    omuTableInt faceTable;  // 240 pagenum --> index
    omuTableInt edgeTable;  // 272 pagenum --> index
    omuTableInt vertTable;  // 304 pagenum --> index

    omuTableInt elementTable;  // 336 pagenum --> index
    omuTableInt elemFaceTable;  // 368 pagenum --> index
    omuTableInt elemEdgeTable;  // 400 pagenum --> index
    omuTableInt nodeTable;  // 432 pagenum --> index

    omuTableInt dtmTable;  // 464 pagenum --> index
    omuTableInt refPointTable;  // 496 pagenum --> index
    omuTableInt ipTable;  // 528 pagenum --> index

    // No one should call copy constructor of base class
    gcuGeomCommandObj(const gcuGeomCommandObj&);
    // Variables used to generate customized pick strings
    bool issueCommand; // 560
    cowListString tempVars; // 568
    bool clearTables; // 600
};
#endif  // #ifdef gcuGeomCommandObj_h