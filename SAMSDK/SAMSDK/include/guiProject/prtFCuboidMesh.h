/* -*- mode: c++ -*- */
#ifndef prtFCuboidMesh_h
#define prtFCuboidMesh_h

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

class prtFCuboidMesh : public prtFFeature
{
public:

    // Constructors, Destructor

    prtFCuboidMesh(
        uint pagenum,
        ftrFeatureList* fl,
        double length,
        double width,
        double height,
        double meshSize);

    prtFCuboidMesh(const prtFCuboidMesh&);
    virtual ~prtFCuboidMesh();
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
    double    _length;
    double    _width;
    double    _height;
    double    _meshSize;

public:

    prtFCuboidMesh(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:

    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFCuboidMesh> prtFCuboidMeshAC;

#endif  // #ifdef prtFCuboidMesh_h