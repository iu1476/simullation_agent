/* -*- mode: c++ -*- */
#ifndef gtkKVMPanRotateZoomStep_h
#define gtkKVMPanRotateZoomStep_h

//
// Begin Local Includes
//

#include <gtkCVM2Enums.h>
#include <gtkKVMStep.h>

#include <smgSceneManagerRole.h>
#include <g3dCamera.h>
#include <gruViewer.h>
#include <smgGliderBase.h>

//
// Forward Declarations.
//

class smgScene;
class modCClickAndDragMethod;

//
// Class definition
//

class gtkKVMPanRotateZoomStep : public gtkKVMStep
{
public:

    gtkKVMPanRotateZoomStep(
        VMModeEnum viewManipulationType,
        bool bCombinedMode,
        bool bAsMovie
    );

    void SetZoomHorizontalDrag(bool bHorizontalDrag)
    {
        m_bZoomHorizontalDrag = bHorizontalDrag;
    }

    void SetCompassMode(smgGliderBase::ActiveEnum eCompassMode,
        sesCPlaneEnum eMainAxis,
        float fScale)
    {
        m_eCompassMode = eCompassMode;
        m_eCompassAxis = eMainAxis;
        m_fCompassScale = fScale;
    }

protected:
    virtual void DirectManipulation_Begin();
    virtual void DirectManipulation_ViewportEnter();
    virtual void DirectManipulation_ViewportLeave();
    virtual void DirectManipulation_DragFirst();
    virtual void DirectManipulation_Drag();
    virtual void DirectManipulation_DragLast();

private:
    // true if the user is performing direct manipulations

    double m_mousePositionAtDragFirst[2]; // 1352; 169; 1360, 170
    bool m_bUseMovie; // 1368
    bool m_bZoomHorizontalDrag; // 1369
    smgGliderBase::ActiveEnum m_eCompassMode; // 1372, 343
    sesCPlaneEnum m_eCompassAxis; // 1376, 344
    float  m_fCompassScale; // 1380, 345
};


#endif  // #ifdef gtkKVMPanRotateZoomStep_h