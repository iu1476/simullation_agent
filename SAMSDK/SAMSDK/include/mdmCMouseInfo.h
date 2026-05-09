/* -*- mode: c++ -*- */
#ifndef mdmCMouseInfo_h
#define mdmCMouseInfo_h


// Begin local includes
#include <qnamespace.h>

#include <clsUid.h>
#include <typTypeTag.h>


// Forward Declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


// Constants
enum mdmCDragTransitionEnm
{
    mdmC_DRAG_NONE,
    mdmC_DRAG_FIRST,
    mdmC_DRAG_MIDDLE,
    mdmC_DRAG_LAST,
    mdmC_CLICK
};

enum mdmCCrossingDirectionEnm
{
    mdmC_CROSSING_ENTER,
    mdmC_CROSSING_LEAVE,
    mdmC_CROSSING_NOCHANGE
};

// Class definition

class mdmCMouseInfo
{
public:

    // Constructors.
    mdmCMouseInfo()
        :   viewid(0), 
            x(0), y(0), z(0),
            pixX(0), pixY(0), pixZ(0),
            dx(0), dy(0), dz(0), 
            dpixX(0), dpixY(0), dpixZ(0),
            button(0), buttonState(0), 
            transition(mdmC_DRAG_NONE),
            modifier(0), 
            viewChange(mdmC_CROSSING_NOCHANGE),
            apertureSize(0), 
            mouseIsPaused(false), 
            clickCount(0)
    {

    }

    // Destructor.
    ~mdmCMouseInfo() {  }

    // Data Access functions
    int ViewId() const { return viewid; }

    float X() const { return x; }

    float Y() const { return y; }

    float Z() const { return z; }

    int PixX() const { return pixX; }

    int PixY() const { return pixY; }

    int PixZ() const { return pixZ; }

    float Dx() const { return dx; }

    float Dy() const { return dy; }

    float Dz() const { return dz; }

    int DpixX() const { return dpixX; }

    int DpixY() const { return dpixY; }

    int DpixZ() const { return dpixZ; }

    int Button() const { return button; }

    int ButtonState() const { return buttonState; }

    int Modifier() const { return modifier; }

    mdmCDragTransitionEnm Transition() const { return transition; }

    int ClickCount() const { return clickCount; }

    mdmCCrossingDirectionEnm ViewChange() const { return viewChange; }

    float ApertureSize() const { return apertureSize; }

    bool MouseIsPaused() const { return mouseIsPaused; }

    // Data Mutating functions
    void SetViewId(int _v) { viewid = _v; }

    void SetX(float _x) { x = _x; }

    void SetY(float _y) { y = _y; }

    void SetZ(float _z) { z = _z; }

    void SetPixX(int _x) { pixX = _x; }

    void SetPixY(int _y) { pixY = _y; }

    void SetPixZ(int _z) { pixZ = _z; }

    void SetDx(float _x) { dx = _x; }

    void SetDy(float _y) { dy = _y; }

    void SetDz(float _z) { dz = _z; }

    void SetDpixX(int _x) { dpixX = _x; }

    void SetDpixY(int _y) { dpixY = _y; }

    void SetDpixZ(int _z) { dpixZ = _z; }

    void SetButton(int _b) { button = _b; }

    void SetButtonState(int _b) { buttonState = _b; }

    void SetModifier(int _k) { modifier = _k; }

    void SetTransition(mdmCDragTransitionEnm _t) { transition = _t; }

    void SetClickCount(int _c) { clickCount = _c; }

    void SetViewChange(mdmCCrossingDirectionEnm _v) { viewChange = _v; }

    void Reset(void);

    void SetPosition(float, float);

    void SetPixPosition(int, int);

    void SetApertureSize(float _a) { apertureSize = _a; }

    void SetMouseIsPaused(bool _p) { mouseIsPaused = _p; }

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    bool IsA(typTypeTag) const;

private:

    int viewid; // 8, 2
    float x; // 12, 3
    float y; // 16, 4
    float z; // 20, 5
    int pixX; // 24, 6
    int pixY; // 28, 7
    int pixZ; // 32, 8
    float dx; // 36, 9
    float dy; // 40, 10
    float dz; // 44, 11
    int dpixX; // 48, 12
    int dpixY; // 52, 13
    int dpixZ; // 56, 14
    int button; // 60, 15
    int buttonState; // 64, 16
    int clickCount; // 68, 17
    int modifier; // 72, 18
    mdmCDragTransitionEnm transition; // 76, 19
    mdmCCrossingDirectionEnm viewChange; // 80, 20
    float apertureSize; // 84, 21
    bool mouseIsPaused; // 88

public:

    // Messaging/Database interface
    mdmCMouseInfo(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


// Class definition

class mdmCCrossingInfo
{

public:

    mdmCCrossingInfo(int _viewid, mdmCCrossingDirectionEnm  _viewChange)
        : viewid(_viewid), viewChange(_viewChange) { }

    // Destructor 
    ~mdmCCrossingInfo() {  }

    // Data Access functions
    int ViewId() const { return viewid; }
    mdmCCrossingDirectionEnm ViewChange() const { return viewChange; }

    // Data Mutating functions
    void SetViewId(int _v) { viewid = _v; }
    void SetViewChange(mdmCCrossingDirectionEnm _v) { viewChange = _v; }


private:

    int viewid;
    mdmCCrossingDirectionEnm viewChange;
};


#endif  // #ifdef mdmCMouseInfo_h