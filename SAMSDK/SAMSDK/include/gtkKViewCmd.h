/* -*- mode: c++ -*- */
#ifndef gtkKViewCmd_h
#define gtkKViewCmd_h

//
// Begin Local Includes
//

#include <g3dCamera.h>

//
// Forward Declarations.
//

class omuArguments;
class g3dSphere;
class g3dCamera;

//
// Class definition
//

class gtkKViewCmd
{
public:
    gtkKViewCmd(int nViewportId, bool bNoLayer = false) :
        vpid(nViewportId), 
        m_bNoLayer(bNoLayer) 
    {

    }

    ~gtkKViewCmd() {}

    // Operators 

    /////////////////////////////
    // Helper Functions
    float Round(float r);

    /////////////////////////////
    // Member functions
    // View Manipulation commands

    void Fit();
    void Previous();
    void Next();

    void SetView(const g3dCamera& newCam, const g3dCamera& origCam, bool ok2fit = false);
    void SaveView(g3dSavedViewIdEnum place, const g3dCamera& cam, int fitFlag);
    void Restore(g3dSavedViewIdEnum face);

    /////////////////////////////
    // Display Option Commands
    void Wire();
    void Hidden();
    void Filled();
    void Shaded();

    void Parallel()    const { SetProjection(g3d_Parallel); }
    void Perspective() const { SetProjection(g3d_Perspective); }
    // Todo: Replace the calls to the two methods above with calls to SetProjection
    void SetProjection(g3dProjectionEnum eProjection) const;

    void Refresh();

    /////////////////////////////
    // Variables.  MUST be declared const since they're public
    const int vpid;

private:

    void FaceName(g3dSavedViewIdEnum place, QString& faceName);
    QString ViewPath(int nVpId) const;
    void IssueCmd(const char* pVpCmd, const char* pXyCmd) const;
    QString DisplayOptionMethod(int vpid);
    QString DisplayOptionObj(int vpid);

    bool m_bNoLayer; // 4
};

#endif  // #ifdef gtkKViewCmd_h