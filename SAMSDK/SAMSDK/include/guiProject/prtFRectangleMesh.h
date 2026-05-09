/* -*- mode: c++ -*- */
#ifndef prtFRectangleMesh_h
#define prtFRectangleMesh_h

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

class prtFRectangleMesh : public prtFFeature
{
public:

    // Constructors, Destructor

    prtFRectangleMesh(
        uint pagenum,
        ftrFeatureList* fl,
        double width,
        double length,
        int widthScale,
        int lengthScale,
        bool isAcousticField);

    prtFRectangleMesh(const prtFRectangleMesh&);
    virtual ~prtFRectangleMesh();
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
    double    _width;
    double    _length;
    int       _widthScale;
    int       _lengthScale;
    bool      _isAcousticField;

public:

    prtFRectangleMesh(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:

    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFRectangleMesh> prtFRectangleMeshAC;

#endif  // #ifdef prtFRectangleMesh_h