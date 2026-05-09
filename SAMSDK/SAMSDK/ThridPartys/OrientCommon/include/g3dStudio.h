/* -*- mode: c++ -*- */
#ifndef g3dStudio_h
#define g3dStudio_h

#ifdef InterfacePragma
#pragma interface
#endif


// begin local includes

#include <QString>
#include <g3dLight.h>

//
// Class definition
//

static const int g3dMaxStudioLights = 8;

class g3dStudio
{
public:

    g3dStudio();
    g3dStudio(const g3dStudio&);

    g3dStudio& operator=(const g3dStudio&);
    bool operator==(const g3dStudio&)    const;
    bool operator!=(const g3dStudio& ref) const { return !operator==(ref); }

    bool& Phong() { return m_bPhong; }
    bool  GetPhong() const { return m_bPhong; }

    bool& LocalViewer() { return m_bLocalViewer; }
    bool  GetLocalViewer() const { return m_bLocalViewer; }

    void  DimLights(bool b) const { m_bDimLights = b; }
    bool  GetDimLights() const { return m_bDimLights; }

    QString& Ambient() { return m_sAmbient; }
    const QString& GetAmbient() const { return m_sAmbient; }

    float& MaterialShininess() { return m_fShininess; }
    float  GetMaterialShininess() const { return m_fShininess; }

    g3dLight& Light(int i) { return m_light[i]; }
    const g3dLight& GetLight(int i) const { return m_light[i]; }

    static int MaxLights() { return g3dMaxStudioLights; }

    void DropCompatability() { m_bCompatability = false; }
    bool GetCompatability() const { return m_bCompatability; }

private:

    // If set, use old style studio placement for lights
    bool m_bCompatability; // 0

    mutable bool m_bDimLights; // 1

    bool m_bPhong; // 2
    bool m_bLocalViewer; // 3
    float m_fShininess;  // 4, 1 Really a material property
    QString m_sAmbient; // 8, 1; 16, 2
    g3dLight m_light[g3dMaxStudioLights]; // 24
};

#endif  // #ifdef g3dStudio_h