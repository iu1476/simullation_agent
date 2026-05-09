/* -*- mode: c++ -*- */
#ifndef prtFSphereMesh_h
#define prtFSphereMesh_h

//
// Includes
//

//
// Begin local includes
//

#include <prtFFeature.h>

//
// Forward Declaration
//
class bmeMesh;

//
// Base class definition
//

class prtFSphereMesh : public prtFFeature
{
public:

    // Constructors, Destructor

    prtFSphereMesh(
        uint pagenum,
        ftrFeatureList* fl,
        double radius,
        int slice,
        bool isAcousticField);

    prtFSphereMesh(const prtFSphereMesh&);
    virtual ~prtFSphereMesh();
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
    double    _radius;
    int       _slice;
    bool      _isAcousticField;

public:

    prtFSphereMesh(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:

    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFSphereMesh> prtFSphereMeshAC;

#endif  // #ifdef prtFSphereMesh_h