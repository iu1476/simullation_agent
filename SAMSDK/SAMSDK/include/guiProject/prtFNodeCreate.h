/* -*- mode: c++ -*- */
#ifndef prtFNodeCreate_h
#define prtFNodeCreate_h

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

class prtFNodeCreate : public prtFFeature
{
public:

    // Constructors, Destructor

    prtFNodeCreate(
        uint pagenum,
        ftrFeatureList* fl,
        double x,
        double y,
        double z,
        int numberOfCopies,
        double dx,
        double dy,
        double dz,
        bool mergeDuplicateNodes,
        double mergingTolerance);

    prtFNodeCreate(const prtFNodeCreate&);
    virtual ~prtFNodeCreate();
    virtual void Suppress(bool user_supp = true);
    virtual void Resume();

    /////////////////////////////
    // Copy
    virtual ftrFeature* Copy() const;

    bool Regenerate(ftrFeatureList*);
    bool OK() const;       			// is feature sanity OK?

protected:
	gslPoint translateOnePoint(gslPoint & point, gslPoint & distance);

private:

    bmeMesh*  _mesh;
    bool      _ok;
    double    _x;
    double    _y;
    double    _z;
    int       _numberOfCopies;
    double    _dx;
    double    _dy;
    double    _dz;
    bool      _mergeDuplicateNodes;
    double    _mergingTolerance;

public:

    prtFNodeCreate(const clsReadVisitor&);
    // Messaging/database interface

    //virtual typTypeTag     DynTypeId() const;

    //static typTypeTag      TypeId();
private:

    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFNodeCreate> prtFNodeCreateAC;

#endif  // #ifdef prtFNodeManager_h