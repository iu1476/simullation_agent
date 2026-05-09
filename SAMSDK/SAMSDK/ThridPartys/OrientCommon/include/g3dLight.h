/* -*- mode: c++ -*- */
#ifndef g3dLight_h
#define g3dLight_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// SECTION: Includes
//

// begin local includes

#include <qstring.h>
#include <g3dPoint.h>

class aioostream;

//
// SECTION: Class definition
//

class g3dLight
{
    friend aioostream& operator<<(aioostream&, const g3dLight&);

public:

    // Default: 
    //      enabled               = false;
    //      ambient               = (0,0,0,1)
    //      diffuse               = (1,1,1,1)
    //      specular              = (1,1,1,1)
    //      position              = (0,0,-1,0,)
    //      constantAttenuation   = 1.0
    //      linearAttenuation     = 0.0
    //      quadraticAttenuation  = 0.0
    g3dLight();
    g3dLight(const g3dLight&);

    // Equality matches floating point values exactly. No Tolerance is used.
    g3dLight& operator=(const g3dLight&);
    bool operator==(const g3dLight&)    const;
    bool operator!=(const g3dLight& ref) const { return !operator==(ref); }

    // Access - Turning a light on or off.
    g3dLight& Turn(bool b = false) { m_bEnabled = b; return *this; }
    bool IsOn() const { return m_bEnabled; }

    // Currently, we have no lights positioned in the model.
    bool IsCameraLight() const { return true; }

    void SetPositionVector(float fLatitudeDegrees, float fLongitudeDegrees);

    // Access
    QString& Ambient() { return m_sAmbient; }
    QString& Diffuse() { return m_sDiffuse; }
    QString& Specular() { return m_sSpecular; }
    g3dPoint& Position() { return m_ptPosition; }
    float& ConstantAttenuation() { return m_fConstantAttenuation; }
    float& LinearAttenuation() { return m_fLinearAttenuation; }
    float& QuadraticAttenuation() { return m_fQuadraticAttenuation; }

    const QString& GetAmbient() const { return m_sAmbient; }
    const QString& GetDiffuse() const { return m_sDiffuse; }
    const QString& GetSpecular() const { return m_sSpecular; }
    const g3dPoint& GetPosition() const { return m_ptPosition; }
    float GetConstantAttenuation() const { return m_fConstantAttenuation; }
    float GetLinearAttenuation() const { return m_fLinearAttenuation; }
    float GetQuadraticAttenuation() const { return m_fQuadraticAttenuation; }

    // These are just to report the passed in values.
    float GetLatitudeDegrees() const { return m_fLatitudeDegrees; }
    float GetLongitudeDegrees() const { return m_fLongitudeDegrees; }


private:

    bool m_bEnabled; // 0
    QString m_sAmbient; // 8, 1; 16, 2
    QString m_sDiffuse; // 24, 3; 32, 4
    QString m_sSpecular; // 40, 5; 48, 6
    g3dPoint m_ptPosition; // 56, 14; 60, 15; 64, 16; 68, 17
    float m_fConstantAttenuation; // 72, 18
    float m_fLinearAttenuation; // 76, 19
    float m_fQuadraticAttenuation; // 80, 20

    float m_fLatitudeDegrees; // 84, 21 Only holds last passed in value
    float m_fLongitudeDegrees;// 88, 22 Only holds last passed in value
};


#endif  // #ifdef g3dLight_h