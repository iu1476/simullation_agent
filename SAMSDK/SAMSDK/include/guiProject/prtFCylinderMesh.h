/* -*- mode: c++ -*- */
#ifndef prtFCylinderMesh_h
#define prtFCylinderMesh_h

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

class prtFCylinderMesh : public prtFFeature
{
public:

    // Constructors, Destructor

    prtFCylinderMesh(
        uint pagenum,
        ftrFeatureList* fl,
        double radius,
        double height,
        double angle,
        int axialCount,
        int circularCount,
        bool isClosed,
        bool isAcousticField);

    prtFCylinderMesh(const prtFCylinderMesh&);
    virtual ~prtFCylinderMesh();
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
    double    _height;
    double    _angle;
    int       _axialCount;
    int       _circularCount;
    bool      _isClosed;
    bool      _isAcousticField;

public:

    prtFCylinderMesh(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:

    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFCylinderMesh> prtFCylinderMeshAC;

#endif  // #ifdef prtFCylinderMesh_h