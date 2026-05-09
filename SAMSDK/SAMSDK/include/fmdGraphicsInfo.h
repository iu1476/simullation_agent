#ifndef fmdGraphicsInfo_h
#define fmdGraphicsInfo_h

// Begin Local Includes

#include <oglUtils.h>  // for OGLFeatureModes enum
#include <fmdViewport.h> // for fmdWindow

class fmdGLImage;

class fmdGraphicsInfo
{
public:
    // Display, Context and drawable have to be explicitly provided as a reminded
    // that they should not be deleted while this object exists!
    // (they could also be obtained through glXGetCurrentDisplay, glXGetCurrentContext,
    // and glXGetCurrentDrawable)
    fmdGraphicsInfo(fmdGLContext* pFXContext, fmdGLImage* pFXImage, fmdWindow fmdWindow);
    ~fmdGraphicsInfo();

    // Determine the versions & capabilities given the current settings
    void Refresh(fmdGLContext* pFXContext, fmdGLImage* pFXImage, fmdWindow fmdWindow);

    OGLFeatureModes CheckGLFeature(GLuint uFeature);

    // Retrieve the OpenGL version reported by the OpenGL driver
    // -1 if we were not yet able to determine them
    int GetGLVersionMajor() const { return m_nGLVersionMajor; }
    int GetGLVersionMinor() const { return m_nGLVersionMinor; }

    // Return the strings provided by OpenGL.
    QString GetGLVersionString() const;
    QString GetGLVendorString() const;
    QString GetGLRendererString() const;
    QString GetGLExtensionsString() const;

    // Returns the part of the version string that was not used to 
    // determine the version
    QString GetGLExtraVersionString() const;

private:

    bool SetContext() const;
    void ClearContext() const;

    // Determine the PolygonOffsetMethod and VertexArrayMethod for the 
    // current context
    void RefreshFeatures();
    /*todo
    // When displaying remotely between some platforms the bits get scrabled
    // and we need to unscrable them to get the right strings.
    char* FixGLXServerString(const char*) const;
    */
    // We need to be able to retrieve the information under the 
    // proper context. Since the context may be changed asynchronously
    // by the display list manager we have to cache the proper context
    // and reset it if necessary
    fmdGLContext* m_pFXContext; // 0, 0
    fmdGLImage* m_pFXImage; // 8, 1
    fmdWindow m_fmdWindow; // 16, 2
    mutable bool m_bDoClearContext;  // 24 Only clear if set by SetContext().

    int  m_nGLVersionMajor; // 28, 7
    int  m_nGLVersionMinor; // 32, 8

    OGLFeatureModes m_ePolygonOffsetMethod; // 36, 9
    OGLFeatureModes m_eVertexArrayMethod; // 40, 10
};


#endif  // #ifndef fmdGraphicsInfo_h