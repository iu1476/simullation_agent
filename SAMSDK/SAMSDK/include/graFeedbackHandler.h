/* -*- mode: c++ -*- */
#ifndef graFeedbackHandler_h
#define graFeedbackHandler_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

#include <gdrBaseRenderer.h>

//
// Forward declarations
//

class g3dPoint;
class g3dColor;
class g3dMarker;
class g3dVector;


//
// Class definition
//


class graFeedbackHandler : public gdrBaseRenderer
{
public:

    // Raw primitives
    virtual void PointImpl(const g3dPoint&, const g3dColor&) = 0;
    virtual void LineImpl(const g3dPoint[2], const g3dColor[2]) = 0;
    virtual void PolygonImpl(const g3dPoint*, const g3dColor*,
        int   nNumPoints, const g3dVector* normal = 0,
        unsigned int uTexture = 0, int nTexCoords = 0,
        const float* pTex = 0) = 0;
    virtual void StringImpl(const QString&, const g3dPoint&,
        const g3dColor&) = 0;
    virtual void MarkerImpl(const g3dMarker&, const g3dPoint&,
        const g3dColor&) = 0;

    virtual void setAnnotationsFlag(bool bFlag) {}
    virtual void FacetNormalsNeeded(bool bFlag) {}
    virtual bool IsAnnotation() { return false; }
};


#endif  // #ifdef graFeedbackHandler_h