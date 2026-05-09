/* -*- mode: c++ -*- */
#ifndef bmgCut_h
#define bmgCut_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <odpCEnums.h>
#include <utiCoordCont3D.h>

//
// SECTION: Forward declarations
//
class g3dPoint;
class g3dVector;
class bmeMesh;
class bmgCutKey;
class bmgCutField;
class odmVariableRef;
//
// SECTION: Class definition
//


class bmgCut
{
public:

    bmgCut();
    bmgCut(odpCCutTypeEnm type);
    bmgCut(const bmgCut* cut);

    virtual ~bmgCut();
    virtual bmgCut* Copy() const = 0;
    virtual bool operator ==(const bmgCut&);
    odpCCutTypeEnm CutType() const { return cutType; }
    bool FollowDeformation() const { return followDeformation; }
    void SetFollowDeformation(bool follow) { followDeformation = follow; }
    bool OverrideAveraging() const { return overrideAveraging; }
    void SetOverrideAveraging(bool override) { overrideAveraging = override; }

    odpCCutReferenceFrameEnm  ReferenceFrame() const { return referenceFrame; }
    void  SetReferenceFrame(odpCCutReferenceFrameEnm frame)
    {
        referenceFrame = frame;
    }
    float Position() const { return position; }
    void SetPosition(float val) { position = val; }

    bool DrawAbove() const { return drawAbove; }
    void SetDrawAbove(bool val) { drawAbove = val; }
    bool DrawCap() const { return drawCap; }
    void SetDrawCap(bool val) { drawCap = val; }
    bool DrawBelow() const { return drawBelow; }
    void SetDrawBelow(bool val) { drawBelow = val; }
    bool DrawFreeBody() const { return drawFreeBody; }
    void SetDrawFreeBody(bool val) { drawFreeBody = val; }
    bool IsXFEM() const { return isXFEM; }
    void SetIsXFEM(bool val) { isXFEM = val; }

    virtual bmgCutField* CreateField(const bmeMesh* mesh,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx, float dsfy, float dsfz,
        g3dPoint* o, g3dVector* axis) const = 0;

    virtual bmgCutKey* CreateKey(const odmVariableRef& ref,
        float dMagX, float dMagY, float dMagZ) const = 0;

protected:
    odpCCutTypeEnm cutType; // 8, 2
    odpCCutReferenceFrameEnm referenceFrame; // 12, 3
    float position; // 16, 4
    bool followDeformation; // 20
    bool overrideAveraging; // 21
    bool drawAbove; // 22
    bool drawBelow; // 23
    bool drawCap; // 24
    bool drawFreeBody; // 25
    bool isXFEM; // 26
};

#endif  // #ifndef bmgCut_h