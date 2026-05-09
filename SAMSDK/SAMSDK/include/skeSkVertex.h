/* -*- mode: c++ -*- */
#ifndef skeSkVertex_h
#define skeSkVertex_h

//
// Includes
//


// Begin local includes
#include <skeTypes.h>
#include <skeGeom.h>
#include <typTypeTag.h>
#include <cowMapUint2Uint.h>
#include <omuPrimEnum.h>
#include <clsUid.h>

//
// Forwards
//

class skeSketch;
class gslPoint;
class geuVtxDescriptor;
class geuEdgeDescriptor;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Handle number types
#ifndef SkVertexHandleTypeDefined
#define SkVertexHandleTypeDefined
#define EnumHandleType int
#define CENTER -3
#define SECOND -2
#define FIRST  -1
// splines knots 0..N take the positive integers
#endif

// Handle draw types
enum skeAxisEndType { skeUNDEFINED, skeEND1, skeEND2 };

// Handle draw types
enum SkVDrawType { NORMAL_VERTEX, DOOMED_VERTEX };

struct OwnerHandle
{
    skeGeom* owner;
    EnumHandleType handletype;
    uint  ownerId;   // for database read/write to avoid writing pointers

};

//
// Class definitions
//

class skeSkVertex
{
public:
    friend class skeSketch;    // so only Sketch can assign id

// Constructors, Destructor

    skeSkVertex(const gslPoint&, EnumHandleType);
    skeSkVertex(const skeSkVertex&);
    ~skeSkVertex();

    // Operators 
    skeSkVertex& operator=(const skeSkVertex&);
    bool operator==(const skeSkVertex&) const;
    bool operator!=(const skeSkVertex&) const;

    const gslPoint& Coords() const;         // vertex point coords
    uint            GetID()  const;         // vertex id

    void SetDrawType(SkVDrawType);            // draw type
    SkVDrawType GetDrawType() const;

    skeGeom* Owner(int = 1) const;     // primary owner of this vertex
    void          SetOwner(skeGeom*,        // set the owner of this vertex
        int = 0);        // 1..nmr owners

    bool       IsOwnedBy(const skeGeom*) const;
    // is referenced by another owner
    uint GetOwnerId(int i = 1) const;       // Ith owner ID

    EnumHandleType HandleType(int = 1) const;
    // get HandleType by index
    EnumHandleType HandleType(const skeGeom*) const;
    // get HandleType by owner
    void SetHandleType(const skeGeom* owner,
        EnumHandleType  ht); // reset owner's HandleType

    int         UseCount() const;       // return the use count

    int         UseCountDecr(const skeGeom*);
    // decrement use count
    // return the new use count

    // Decrement the use count that matches a particular handletype
    int UseCountDecrement(const skeGeom* owner,
        EnumHandleType ht);

    skeSkVertex* UseCountIncr(EnumHandleType);
    // increment use count with
    // another owner. return the
                // new skeSkVertex

    // Messaging/database interface
    // DANGER:  I have made DynTypeId *nonvirtual* because no one inherits from
    //          skeSkVertex. If this changes, then make DynTypeId virtual.
    typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    geuVtxDescriptor* VtxDescriptor(void) const
    {
        return _vtx_descriptor;
    }
    void SetVtxDescriptor(geuVtxDescriptor* in) { _vtx_descriptor = in; }

    geuEdgeDescriptor* EdgeDescriptor(void) const
    {
        return _edge_descriptor;
    }
    void SetEdgeDescriptor(geuEdgeDescriptor* in) { _edge_descriptor = in; }

    void GetDatumPointDescriptor(
        uint& dtmpt_id,
        uint& dtmpg_no) const
    {
        dtmpt_id = _dtmpt_id; dtmpg_no = _dtmpt_pagenum;
    }

    void GetDatumAxisDescriptor(
        uint& dtmax_id,
        uint& dtmpg_no,
        skeAxisEndType& ax_end) const
    {
        dtmax_id = _dtmax_id; dtmpg_no = _dtmax_pagenum; ax_end = _dtmax_end;
    }

    void SetDatumPointDescriptor(
        uint dtmpt_id,
        uint dtmpg_no)
    {
        _dtmpt_id = dtmpt_id; _dtmpt_pagenum = dtmpg_no;
    }

    void SetDatumAxisDescriptor(
        uint dtmax_id,
        uint dtmpg_no,
        skeAxisEndType ax_end)
    {
        _dtmax_id = dtmax_id; _dtmax_pagenum = dtmpg_no; _dtmax_end = ax_end;
    }

    bool GetIsConstraining(void) const { return _isConstraining; }
    void SetIsConstraining(bool tf) { _isConstraining = tf; }

    // Data

    gslPoint* _point;               // point (public)

private:
    uint        _id;                  // point id
    SkVDrawType   _draw_type;           // normal or deleted
    int         _use_count;           // how many geoms reference this

    OwnerHandle* _oh;                 // list of owner/handles
    int         szOwners;             // high water mark

    geuVtxDescriptor* _vtx_descriptor; // associated vertex on gmodel
    geuEdgeDescriptor* _edge_descriptor; // associated coedge center on gmodel
    uint              _dtmpt_id;       // associated datum point id
    uint              _dtmpt_pagenum;  // pagenum for datum point
    uint              _dtmax_id;       // associated datum axis id
    skeAxisEndType     _dtmax_end;      // which end of axis?
    uint              _dtmax_pagenum;  // pagenum for datum axis
    bool                _isConstraining; // does this vertex constrain sketch? 

public:

    // Messaging/Database interface
    skeSkVertex(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
    clsUid m_OwnerIdClsUid;
    clsUid m_HandleTypeClsUid;
};

typedef omuPrimEnum<skeAxisEndType, 1> skeAxisEndTypeConst;
typedef omuPrimEnum<SkVDrawType, 1> skeSkVDrawTypeConst;

#endif  // #ifdef SkVertex_h