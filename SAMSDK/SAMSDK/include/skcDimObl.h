/* -*- mode: c++ -*- */
#ifndef skcDimObl_h
#define skcDimObl_h

//
// Includes
//
#include <QString>

// Begin local includes
#include <skcDim.h>
#include <gslVector.h>
#include <typTypeTag.h>

class pntPrettyPrint;
class skcSketch;
class skcVertex;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

//
// Class definition
//

class skcDimObl : public skcDim
{
public:
    friend class skcSketch;    // so only Sketch can assign id

    // Constructors, Destructor

    skcDimObl(const skcVertex* vertex1, const skcVertex* vertex2,
        gslPoint textPoint, bool isReference = false);
    skcDimObl(const skcDimObl& obj);

    ~skcDimObl();

    virtual skcDim* Copy()const;

    // Inquiry functions
    const skcVertex* GetVertex1() const;
    const skcVertex* GetVertex2() const;
    gslVector Direction() const;

    virtual int GetNmrEntities()const;
    virtual const skcEntity* ConstGetEntity(int i)const;

    virtual void RecoverPointersFromIds(skcSketch& sketch);

    /// Update geom/vertex ids given a map of old ids to new ids
    void UpdateEntityIds(
        const omiIntTableInt& geomMap,
        const omiIntTableInt& vertexMap
    );

    virtual bool RecreateDcmData(skcSketch& sketch);

    virtual void TextAndArrow(
        gslPoint& start,
        gslPoint& end,
        gslPoint& text,
        gdrPositionEnum& pos
    ) const;

    virtual bool LeaderLines(
        gslPoint& start1,
        gslPoint& end1,
        gslPoint& start2,
        gslPoint& end2
    ) const;

    void GetLeaderPoints(
        gslPoint& lAspt,
        gslPoint& lAept,
        gslPoint& lBspt,
        gslPoint& lBept
    ) const;

    virtual bool IsOutOfDate()const;
    virtual void Regenerate();

    /// Update info in dimension if the dim has been transformed for
    /// a mirror operation
    virtual void UpdateForMirror();

    virtual void SetTextPoint(const gslPoint& pnt);
    virtual QString GetUpdatedText(const QString& valText)const;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    //new database interface functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcDimObl(const clsReadVisitor& rv);//new constructor for database
    //interface
// Variables.  

protected:

private:
    int _vertexId1; // 64, 16
    int _vertexId2; // 68, 17
    const skcVertex* _vertex1; // 72, 9
    const skcVertex* _vertex2; // 80, 10
    gslPoint _leaderA_spt; // 88, 11
    gslPoint _leaderA_ept; // 128, 16
    gslPoint _leaderB_spt; // 168, 21
    gslPoint _leaderB_ept; // 208, 26
private:
    clsUid m_ClsUid;

};

#endif  // #ifdef skcDimObl_h