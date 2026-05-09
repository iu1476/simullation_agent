/* -*- mode: c++ -*- */
#ifndef prtFPlateWithHole_h
#define prtFPlateWithHole_h

//
// Includes
//

//
// Begin local includes
//

#include <prtFFeature.h>
using namespace std;




//
// Forward Declaration
//
class bmeMesh;

//
// Base class definition
//

class prtFPlateWithHole : public prtFFeature
{
public:

    // Constructors, Destructor

    prtFPlateWithHole(
        uint pagenum,
        ftrFeatureList* fl,
        double length,
        double width,
        double radius,
        int nx,
        int ny,
        int nCircle,
		QString enableTriElement

    );

    prtFPlateWithHole(const prtFPlateWithHole&);
    virtual ~prtFPlateWithHole();
    virtual void Suppress(bool user_supp = true);
    virtual void Resume();

    /////////////////////////////
    // Copy
    virtual ftrFeature* Copy() const;

    bool Regenerate(ftrFeatureList*);
    bool OK() const;       			// is feature sanity OK?

protected:

private:
    bmeMesh* _mesh;
    bool      _ok;
    double    _length;
    double    _width;
    double    _radius;
    int _nx;
    int _ny;
    int _nCircle;
	QString _enableTriElement;

public:
    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;

    static typTypeTag TypeId();



private:

    clsUid m_ClsUid;
};

#endif  // #ifdef prtFRectangleMesh_h


