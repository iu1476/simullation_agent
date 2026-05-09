/* -*- mode: c++ -*- */
//
// File Name: skcDim.h
// 

#ifndef skcDim_h
#define skcDim_h

//
// Includes
//
// Begin local includes

#include <typTypeTag.h>

#include <gdrTypes.h>
#include <skcRelation.h>
#include <QString>
#include <QString>
#include <omiIntTableInt.h>
#include <skcTypes.h>
#include <clsUid.h>
#include <clsIntCOW.h>
// End local includes

class skcSketch;
class skcEntity;
class bioOfilter;
class bioIfilter;
class pntPrettyPrint;
class gslPoint;
class gslMatrix;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

typedef void dnode;

//
// Base class definition
//

class skcDim : public skcRelation
{
public:
    // so only Sketch can assign id
    friend class skcSketch;

    // Constructors, Destructor
    skcDim();
    skcDim(const skcDim&);
    virtual ~skcDim();

    virtual skcDim* Copy()const = 0;

    // Member functions

    virtual int GetNmrEntities()const = 0;
    virtual const skcEntity* ConstGetEntity(int i)const = 0;

    virtual void RecoverPointersFromIds(skcSketch& sketch) = 0;
    /// Update geom/vertex ids given a map of old ids to new ids
    virtual void UpdateEntityIds(const omiIntTableInt& geomMap, const omiIntTableInt& vertexMap) = 0;
    virtual bool RecreateDcmData(skcSketch& sketch) = 0;

    virtual bool Drawable() const;

    virtual void TextAndArrow(
        gslPoint& start, gslPoint& end,
        gslPoint& text, gdrPositionEnum& pos
    ) const = 0;
    virtual bool LeaderLines(
        gslPoint& start1, gslPoint& end1,
        gslPoint& start2, gslPoint& end2) const = 0;

    virtual bool IsOutOfDate()const;
    virtual void Regenerate();
    gdrPositionEnum ComputeLocation(const gslPoint&, const gslPoint&) const;

    virtual void Scale(double scale);
    /// Update info in dimension if the dim has been transformed for
    /// a mirror operation
    virtual void UpdateForMirror();
    virtual void Transform(const gslMatrix& xform);

    double GetValue()const;
    void SetValue(const double& in);

    bool IsReference()const { return _isReference; }

    void SetReference(bool ref) { _isReference = ref; }
    void UpdateIfRefChanged(skcSketch& sketch);
    QString Text(const skcSketch* sketch, int precision, bool displayNameOn) const;

    virtual void SetTextPoint(const gslPoint& pnt);
    virtual QString GetUpdatedText(const QString& valText) const = 0;
    // messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    //new database functions
    skcDim(const clsReadVisitor& rv);//new constructor for database
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    static void CowDtor(clsIntCOW* cow);

    // Variables.  MUST be declared const since they're public
protected:
    bool _isReference; // 32
    double _text_offset; // 40, 5
private:
    //memeber function
    double  _value; // 48, 6
    //    skcStatus        _status;

    clsUid m_ClsUid;
};

#endif  // #ifdef skcDim_h