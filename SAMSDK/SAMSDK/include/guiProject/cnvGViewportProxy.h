/* -*- mode: c++ -*- */
#ifndef cnvGViewportProxy_h
#define cnvGViewportProxy_h

#ifdef InterfacePragma
#pragma interface
#endif


//
// Includes
//

// Begin local includes
#include <qryGProxy.h>
#include <sesCCmdKeyword.h>
#include <sesCSymConst.h>
#include <cowListString.h>

//
// Class definition
//

class cnvGViewportProxy : public qryGProxy
{

public:

    // Constructor and destructor:

    cnvGViewportProxy(const QString& vpName, bool synch = true);
    cnvGViewportProxy(int vpId, bool synch = true);
    cnvGViewportProxy(bool synch = true);

    ~cnvGViewportProxy();

    const QString GetVpName() const { return m_vpName; }

    QString GetCurrentLayerName();
    sesCDisplayModeEnm GetDisplayMode();
    bool GetApplyLinkedCommands();

    cowListString GetVisibleLayers();

private:

    // Copy constructor and operators with no definitions:
    cnvGViewportProxy(const cnvGViewportProxy&);
    cnvGViewportProxy& operator=(const cnvGViewportProxy&);
    int operator==(const cnvGViewportProxy&) const;
    int operator!=(const cnvGViewportProxy&) const;

    const QString m_vpName; // 360, 45; 368, 46

};

#endif  // #ifdef cnvGViewportProxy_h