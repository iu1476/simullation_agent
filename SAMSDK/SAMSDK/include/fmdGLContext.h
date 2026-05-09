#ifndef fmdGLContext_H
#define fmdGLContext_H

// begin local includes

#include <QOpenGLContext>

class fmdGLImage;
class fmdGLVisual;

class QPaintDevice;

/**
* A GL context is an object representing the OpenGL state information.
* Multiple GL context may share display lists to conserve memory.
* When drawing multiple windows, it may be advantageous to share not only
* display lists, but also GL contexts.  Since the GL context is created
* for a certain frame-buffer configuration, sharing of GL contexts is
* only possible if the windows sharing the GL context all have the same
* GL visual.
* However, display lists may be shared between different GL contexts.
*/
class fmdGLContext : public QOpenGLContext
{
    Q_OBJECT

protected:
    QPaintDevice* imageDC; // 96, 12

public:
    fmdGLContext(QObject* parent = nullptr);

    /// Detach the server-side resources for this window 
    virtual bool create();

    /// Make OpenGL context current prior to performing OpenGL commands
    bool makeCurrent(QSurface* drawable);

    /// Make OpenGL context non current
    void doneCurrent();

    /// Swap front and back buffer
    void swapBuffers();

    /// Make OpenGL image context current prior to performing OpenGL commands
    bool beginImage(fmdGLImage* pImage);

    /// Make OpenGL image context non current 
    void endImage(fmdGLImage* pImage);

    /// Destructor
    virtual ~fmdGLContext();

private:
    fmdGLContext(const fmdGLContext&);
    fmdGLContext& operator=(const fmdGLContext&);
};

#endif