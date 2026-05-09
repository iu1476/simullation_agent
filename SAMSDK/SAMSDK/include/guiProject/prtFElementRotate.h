/* -*- mode: c++ -*- */
#ifndef prtFElementRotate_h
#define prtFElementRotate_h

//
// Includes
//

//
// Begin local includes
//

#include <prtFFeature.h>
#include <omuPrimTuple.h>
#include <bmeTypes.h>
//
// Forward Declaration
//
class bmeMesh;

//
// Base class definition
//

class prtFElementRotate : public prtFFeature
{
public:

    // Constructors, Destructor

    prtFElementRotate(
        uint pagenum,
        ftrFeatureList* fl,
        QString region,
        bool copy,
        int axis,
        omuPrimTuple point1,
        omuPrimTuple point2,
        double angle,
        int numberOfTimes);

    prtFElementRotate(const prtFElementRotate&);
    virtual ~prtFElementRotate();
    virtual void Suppress(bool user_supp = true);
    virtual void Resume();

    /////////////////////////////
    // Copy
    virtual ftrFeature* Copy() const;

    bool Regenerate(ftrFeatureList*);
    bool OK() const;       			// is feature sanity OK?

protected:

private:

    bmeMesh*  _mesh;
    bool      _ok;
    QString _region;
    bool _copy;
    int _axis;
    omuPrimTuple _point1;
    omuPrimTuple _point2;
    double _angle;
    int _numberOfTimes;

public:

    prtFElementRotate(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:
    clsUid m_ClsUid;
    QList<double> prtFElementRotate::rotateAlongVector(QList<double>point, QList<double>point1, QList<double>point2, double angle);
};


typedef ftrAccessor<prtFElementRotate> prtFElementRotateAC;

#endif  // #ifdef prtFElementManager_h