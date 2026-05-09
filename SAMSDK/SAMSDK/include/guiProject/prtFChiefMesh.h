/* -*- mode: c++ -*- */
#ifndef prtFChiefMesh_h
#define prtFChiefMesh_h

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

class prtFChiefMesh : public prtFFeature
{
public:

    // Constructors, Destructor

    prtFChiefMesh(
        uint pagenum,
        ftrFeatureList* fl,
        double x,
        double y,
        double z);

    prtFChiefMesh(const prtFChiefMesh&);
    virtual ~prtFChiefMesh();
    virtual void Suppress(bool user_supp = true);
    virtual void Resume();

    /////////////////////////////
    // Copy
    virtual ftrFeature* Copy() const;

    bool Regenerate(ftrFeatureList*);
    bool OK() const;       			// is feature sanity OK?
	
public:
    double X() const { return _x; }
    double Y() const { return _y; }
    double Z() const { return _z; }
private:
	double    _x;
	double    _y;
	double    _z;
protected:


public:

    prtFChiefMesh(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:

    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFChiefMesh> prtFChiefMeshAC;

#endif  // #ifdef prtFChiefMesh_h