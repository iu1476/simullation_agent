/* -*- mode: c++ -*- */
#ifndef sesGCurrentViewProxy_h
#define sesGCurrentViewProxy_h

#ifdef InterfacePragma
#pragma interface
#endif


//
// Includes
//

// Begin local includes
#include <g3dColor.h>
#include <qryGProxy.h>
#include <sesGSessionState.h>
#include <sesCCmdKeyword.h>
#include <sesCColorCmdKeyword.h>
#include <sesCSymConst.h>

//
// Forward declarations
//
//
// Class definition
//

class sesGCurrentViewProxy : public qryGProxy
{

public:
    // Constructor and destructor:
    sesGCurrentViewProxy();
    ~sesGCurrentViewProxy();
    void Output();
    void GetCurrentID(int& id) const
    {
        id = sesGSessionState::Instance()->GetCurrentViewportID();
    }

    QString GetCurrentVpName() const
    {
        return sesGSessionState::Instance()->GetCurrentViewportName();
    }

    QString GetCurrentLayerName()
    {
        QString layerName; Get(sesC_viewport_currentLayer_Kwd, layerName); return layerName;
    }

    sesCViewManipEnm GetViewManipMode()
    {
        sesCViewManipConst eMode; Get(sesC_viewport_viewManipLayers_Kwd, eMode); return (sesCViewManipEnm)eMode;
    }

    sesCColorModeEnm GetColorMode()
    {
        sesCColorModeEnmConst cMode; Get(sesC_ColorModeKwd, cMode); return (sesCColorModeEnm)cMode;
    }

    cowListInt GetActiveColorModes();
    QString GetUnassignedColor();
    double GetTranslucency();
    bool HasGlobalTranslucency();

    QString CurrentViewportName();

    // interface to allow client to register and be notified when the  current
    // viewport changes to a different viewport.  This is different from the
    // base register method which will notify the client when anything within
    // the current viewport changes
    void
        RegisterForCurrencyChange(
            QryCBProc,              // client notification method
            void*			// client this ptr data
        );

    void
        UnregisterForCurrencyChange(
            QryCBProc,              // client notification method
            void*			// client this ptr data
        );

private:

    // Copy constructor and operators with no definitions:
    sesGCurrentViewProxy(const sesGCurrentViewProxy&);
    sesGCurrentViewProxy& operator=(const sesGCurrentViewProxy&);
    int operator==(const sesGCurrentViewProxy&) const;
    int operator!=(const sesGCurrentViewProxy&) const;

    static void SessionCB(void*, bool);
    int currentVid; // 360, 90

    // save notification method and client data supplied during registration
    // This is a separate list of clients only interested when the  current
    // viewport changes to a different viewport
    DataListType    changeDataList; // 368
    ProcListType    changeProcList; // 400
    void ChangeNotify(bool flag = true);
    bool notifyingChangeClients; // 432
};


#endif  // #ifdef sesGCurrentViewProxy_h