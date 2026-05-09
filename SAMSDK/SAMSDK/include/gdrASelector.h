#ifndef gdrASelector_h
#define gdrASelector_h

// begin local includes
#include <gdrRenderer.h>

class gdrASelector : public gdrRenderer
{
public:
    gdrASelector();
    virtual ~gdrASelector();

    gdrASelector& operator()() { return *this; }

    virtual void Image(const gdrImage&) { }

    g3dHitCriteriaEnum  GetCriteria()     const { return m_eCriteria; }
    g3dApertureTypeEnum GetApertureType() const { return m_eApertureType; }

    virtual bool HitDetected(float* depth = 0, g3dPoint* sample = 0) = 0;

    void HitCriteria(g3dHitCriteriaEnum e)
    {
        //  DEVNOTE:  The OpenGL version of the selector can only support
        //  	      g3dInsideCrossing and g3dOutside.  So, all other
        //  	      settings are disabled until needed .  SJG
        //  DEVNOTE:  The OpenGL version of the selector is disabled. SJG
        //	assert( g3dInsideCrossing == e || g3dOutside == e );

        m_eCriteria = e;
    }

    // WARNING: SetBoxApBuffer MUST be called BEFORE final ModelXForm()
    //                                    and AFTER Camera()
    virtual void SetBoxApBuffer(const float xMM, const float yMM) = 0;

    virtual bool InRange(float fX, float fY, float fZ, float fRadius, int nClipPlanes);
    // nClipPlanes : -2 for ignore clip planes, -1 for all defined clip planes, or plane number for single clip plane


protected:
    g3dHitCriteriaEnum     m_eCriteria; // 6632, 1658 
    g3dApertureTypeEnum    m_eApertureType; // 6636, 1659
};

#endif  // #ifdef gdrASelector_h