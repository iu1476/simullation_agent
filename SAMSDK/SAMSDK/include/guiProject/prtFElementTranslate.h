/* -*- mode: c++ -*- */
#ifndef prtFElementTranslate_h
#define prtFElementTranslate_h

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

class prtFElementTranslate : public prtFFeature
{
public:

    // Constructors, Destructor

    prtFElementTranslate(
        uint pagenum,
        ftrFeatureList* fl,
        QString region,
        bool copy,
        omuPrimTuple distance,
        int numberOfTimes);

    prtFElementTranslate(const prtFElementTranslate&);
    virtual ~prtFElementTranslate();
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
    omuPrimTuple _distance;
    int _numberOfTimes;

public:

    prtFElementTranslate(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:
    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFElementTranslate> prtFElementTranslateAC;

#endif  // #ifdef prtFElementManager_h