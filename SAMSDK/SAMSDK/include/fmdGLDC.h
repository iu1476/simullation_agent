#ifndef fmdGLDC_h
#define fmdGLDC_h

// begin local includes
#include <QOpenGLWindow>
#include <QOpenGLFunctions>

class QOpenGLPaintDevice;
class QPaintEvent;

class fmdGLContext;
class fmdGLVisual;

class fmdGLDC : public QOpenGLWindow, protected QOpenGLFunctions
{
    Q_OBJECT

protected:
    virtual void initializeGL();

private:
    fmdGLDC	*sgnext;  // 232, 29 Share group next in share list
    fmdGLDC	*sgprev;  // 240, 30 Share group previous in share list

protected:
    fmdGLContext *context; // 248, 31 GL Context
    bool ownContext; // 256

private:
    fmdGLDC(const fmdGLDC&) = delete;
    fmdGLDC &operator=(const fmdGLDC&) = delete;

public:    
    /// Construct an OpenGL-capable canvas, with a shared OpenGL context.
    fmdGLDC(QWindow* p, fmdGLContext *sctx);
 
    /// Destructor
    virtual ~fmdGLDC();
};

#endif