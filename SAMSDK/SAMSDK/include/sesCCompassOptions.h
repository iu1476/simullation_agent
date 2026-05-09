/* -*- mode: c++ -*- */
#ifndef sesCCompassOptions_h
#define sesCCompassOptions_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

#include <sesCCanvasEnums.h>


#define  sesCShowCompassKwd    "compass"
#define  sesCCompassPlaneKwd   "compassPrivilegedPlane"
#define  sesCCompassScaleKwd   "compassScale"


//
// Forward declarations
//

//
// Class definition
//

// Using same enum values as dtmF_DatumEnums.h
enum sesCPlaneEnum
{
    sesC_PlaneXY = 1,
    sesC_PlaneYZ,
    sesC_PlaneXZ
};


class sesCCompassOptions
{
public:
    sesCCompassOptions();
    sesCCompassOptions(const sesCCompassOptions& other);

    sesCCompassOptions& operator=(const sesCCompassOptions&);

    bool operator==(const sesCCompassOptions& obj) const;
    bool operator!=(const sesCCompassOptions& obj) const { return !operator==(obj); }

    void SetShow(bool bShow) { m_bShow = bShow; }
    bool Show() const { return  m_bShow; }

    void SetLockToScreen(bool bLock) { m_bLockedToScreen = bLock; }
    bool LockToScreen() const { return  m_bLockedToScreen; }

    void SetPrivilegedPlane(sesCPlaneEnum e) { m_ePrivilegedPlane = e; }
    sesCPlaneEnum PrivilegedPlane() const { return m_ePrivilegedPlane; }

    void  SetScale(float fScale) { m_fScale = fScale; }
    float Scale() const { return   m_fScale; }

private:

    bool m_bShow; // 0, 0
    bool m_bLockedToScreen; // 1, 1 NYI

    sesCPlaneEnum m_ePrivilegedPlane; // 4, 1

    float m_fScale;  // 8,2 Internal means of adjusting size
};


#endif  // #ifdef sesCCompassOptions_h