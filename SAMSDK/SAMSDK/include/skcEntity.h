/* -*- mode: c++ -*- */
#ifndef skcEntity_h
#define skcEntity_h
//
// Includes
//

// Begin local includes

#include <typTypeTag.h>

#include <gslMatrix.h>
#include <gslPoint.h>
#include <skcTypes.h>
#include <clsUid.h>

// End local includes


class skcSketch;
typedef void gnode;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;


enum skcDrawType
{
    skc_FOREGROUND = 0,             // profile-building geom sketched by user
    skc_BACKGROUND,             // projected reference geometry
    skc_CONSTRUCTION,           // construction geometry
    skc_TEMP_CONSTRUCTION,       // temporary construction geometry
    skc_PREVIEW,
    skc_USER_CONSTRUCTION        // geometry set as construction geom by the user
};

typedef omuPrimEnum<skcDrawType, 1> skcDrawTypeConst;

class skcEntity
{
public:

    friend class skcSketch;    // so only Sketch can assign id

// Constructors, Destructor

    skcEntity();
    skcEntity(const skcEntity&);
    virtual ~skcEntity();

    // Operators 

    skcEntity& operator=(const skcEntity&);
    bool operator==(const skcEntity&) const;
    bool operator!=(const skcEntity&) const;

    // Member functions

    virtual void RecreateDcmData(skcSketch& sketch);
    gnode* GetDcmNode()const;
    void SetDcmNode(gnode* node);
    void* GetDimensionSystem()const { return _dsp; }

    bool IsFixed(skcSketch& sketch)const;
    virtual void Transform(const gslMatrix& transMat);
    int GetID() const;
    void SetID(int id) { _id = id; }

    void SetDrawType(skcDrawType);                   // draw type
    skcDrawType GetDrawType() const;

    bool IsOK() const;
    void SetOK(bool tf);

    void SetStatus(skcStatus st) { _status = st; }
    skcStatus GetStatus()const { return _status; }

    bool IsInternal()const { return _internal; }
    void SetInternal(bool tf) { _internal = tf; }

    bool IsMoved()const { return _ismoved; }
    void SetIfMoved(bool bmoved) { _ismoved = bmoved; }

    virtual gslPoint GetPointOn()const = 0;

    // for database streaming

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    //new database functions
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcEntity(const clsReadVisitor& rv);//new constructor for database

protected:
    gnode* _gnode; // 8, 1
    int           _id; // 16, 4
    bool          _ok; // 20,
    void* _dsp; // 24, 3

    bool          _ismoved; // 32
    skcStatus _status; // 36, 9

    bool          _internal; ///< 40 user visible or not
    skcDrawType  _drawType; // 44
private:
    clsUid m_ClsUid;
};



#endif  // #ifdef Entity_h