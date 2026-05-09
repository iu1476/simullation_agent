/* -*- mode: c++ -*- */
#ifndef gtkKVMStep_h
#define gtkKVMStep_h


//
// Begin Local Includes
//

#include <gtkCVM2Enums.h>
#include <modCStep.h>

#include <smgSceneManagerRole.h>
#include <g3dCamera.h>
#include <g3dPoint.h>
#include <gruViewer.h>
#include <cowListString.h>


//
// Forward Declarations.
//

class smgScene;
class modCClickAndDragMethod;
class modCButtonMethod;
class modCTreeMethod;

typedef smgScene* gtkScenePtr;
COWLIST_DECL(gtkScenePtr, gtkListScenePtr);
COWCOW_DECL(gtkScenePtr);

typedef gruViewer* gtkViewerPtr;
COWLIST_DECL(gtkViewerPtr, gtkListViewerPtr);
COWCOW_DECL(gtkViewerPtr);

//
// Class definition
//

class gtkKVMStep : public modCStep
{
public:

    gtkKVMStep(VMModeEnum viewManipulationType,
        bool bCombinedMode = false,
        bool bAsMovie = false);

    virtual ~gtkKVMStep();


    // Steps interface

    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();
    virtual void Done(modCMethod* pMethod);

    virtual void DirectManipulation(
        DirectManipReason,
        modCMethod*
    );
    // Mouse motion for view manipulation
    virtual void ValueChanged(modCMethod* pMethod);


    int getViewportID() const { return m_nCurrViewportID; }
    bool needPick() const { return b_pickingPoint; }
    bool AreViewportsLocked() { return m_bAllViewportsLocked; }
    void CleanupLinkedViewports();

protected:
    virtual void DirectManipulation_Begin();
    virtual void DirectManipulation_End();
    virtual void DirectManipulation_ViewportEnter();
    virtual void DirectManipulation_ViewportLeave();
    virtual void DirectManipulation_DragFirst();
    virtual void DirectManipulation_Drag();
    virtual void DirectManipulation_DragLast();

    void DisplayValueChangeError() const;
    // This method should be invoked from the redefinition of
    // ValueError if:
    // . not dragging
    // . there has been a click
    // . the scene pointer is NULL
    // It generates a wip_Error

    VMModeEnum m_viewManipulationMode; // 40, 10
    int  m_nCurrViewportID; // 44, 11
    int  m_nViewportID_OnViewportEnter; // 48, 12
    int m_nCursorID; // 52, 13
    bool m_bCursorEnteredViewport; // 56
    bool m_bDragging; // 57
    bool m_bCombinedMode; // 58
    // true while dragging; false otherwise
    bool m_bAsMovie; // 59

    smgSceneManagerRole& m_refSceneManagerRole; // 64, 8
    smgScene* m_pScene; // 72, 9
    gruViewer	 m_gruViewer; // 80

    cowListString ctr_buttons; // 1128 define resource string for set rotation center button
    cowListString mb3_buttons; // 1160
    cowListString  m_buttonAliases; // 1192
    modCButtonMethod* m_centerMethod; // 1224, 153
    bool    b_pickingPoint; // 1232
    modCClickAndDragMethod* m_pClickDragMethod; // 1240, 155
    // method used to get mouse information
    // Processing viewports which are locked
    gtkListScenePtr	m_scenePtrList; // 1248
    gtkListViewerPtr m_viewerPtrList; // 1280
    bool		m_bAllViewportsLocked; // 1312
    int			m_nNumberOfLinkedViewports; // 1316, 329
    // Do not allow tree interaction
    modCTreeMethod* m_modelTreeMethod; // 1320, 165
    bool    m_modelTreeMethodFirstCB; // 1328
    modCTreeMethod* m_viewerTreeMethod; // 1336, 167
    bool    m_viewerTreeMethodFirstCB; // 1344

private:
    bool		m_bInDragLast; // 1345
};


#endif // #ifdef gtkKVMStep_h