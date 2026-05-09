/* -*- mode: c++ -*- */
#ifndef cnvGMdiChild_h
#define cnvGMdiChild_h

#ifdef InterfacePragma
#pragma interface
#endif

// Forward declarations
class cnvCPostingData;
class cnvGMdiChild;
class cnvGMdiClient;
class cnvGViewport;
//
// Begin Local Includes
//
#include <QMdiSubWindow>
#include <cnvCBoundingBox.h>
#include <omnSimpleCallback.h>

typedef omnSimpleCallback<cnvGMdiChild> cnvGMdiChildCancelCB;

class cnvGMdiChild : public QMdiSubWindow
{
    Q_OBJECT
public slots:
    /*todo
    int onUpdWindow(QObject*, uint, void*);
    int onCmdMinimize(QObject*, uint, void*);
    int onCmdRestore(QObject*, uint, void*);
    int onCmdMaximize(QObject*, uint, void*);
    int onCmdDoMaximize(QObject*, uint, void*);
    int onCmdDelete(QObject*, uint, void*);
    int onLeftBtnRelease(QObject*, uint, void*);
    int onRightBtnRelease(QObject*, uint, void*);
    int onRightBtnPress(QObject*, uint, void*);
    int onMotion(QObject*, uint, void*);
    int onRestore(QObject*, uint, void*);
    int onMinimize(QObject*, uint, void*);
    int onSelected(QObject*, uint, void*);
    int onDeselected(QObject*, uint, void*);
    int onPaint(QObject*, uint, void*);
    int onKeyPress(QObject*, uint, void*);
    */
public:
    // Constructors, Destructor
    cnvGMdiChild(
        cnvGMdiClient* p,
        const QString& name,
        QIcon* ic = NULL,
        QMenu* mn = NULL
    );

    ~cnvGMdiChild();
    void create();
    void updateFocusAppearance();
    void setViewportTitle(const QString& title);

    int  GetID() const { return objectID; }
    void SetID(int _id) { objectID = _id; } // MOs have an identifier.
    void SetName(const QString& _name) { objectName = _name; }// MOs have a name.
    QString GetName() const { return objectName; }
    void SetViewport(cnvGViewport* vp) { myView = vp; } /// Set the associated viewport.
    cnvGViewport* GetViewport() const { return myView; }

    void ProcessDeleteCmd();
    void ProcessMaximize();
    void ProcessMinimize();
    void ProcessRestore();

    QString getMaximizeCmd() const;
    QString getMinimizeCmd() const;
    QString getRestoreCmd() const;
    QString getMakeCurrentCmd() const;
    QString getBringToFrontCmd() const;
    QString getDeleteCmd() const;

    /// Maximize MDI Child
    virtual void maximize(bool notify = false);

    /// Minimize/iconify MDI Child
    virtual void minimize(bool notify = false);

    /// Restore MDI Child to normal
    virtual void restore(bool notify = false);

    void CancelComplete(bool);
    virtual void move(int x, int y);
    virtual void resize(int w, int h);
    virtual void position(int x, int y, int w, int h);

    // Immediately ends the transition between restored/maximized/minimized
    // states. Normally, the transition would end at the next layout.
    void endStateTransition();

protected:
    void cancelDrag();
    void makeCurrent();
    void sendCommand(const QString& cmd);
private:
    cnvGMdiChild(const cnvGMdiChild&);
    cnvGMdiChild& operator=(const cnvGMdiChild&);
    int objectID; // 376, 94
    QString objectName; // 384, 48; 392, 49
    cnvGMdiClient* drawwid; // 400, 50
    cnvGViewport* myView; // 408, 51
    cnvGMdiChildCancelCB* cancelCB; // 416, 52
    bool transitioning; // 424
};

#endif  // #ifdef cnvGMdiChild_h