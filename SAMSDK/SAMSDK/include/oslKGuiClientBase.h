/* -*- mode: c++ -*- */
#ifndef oslKGuiClientBase_h
#define oslKGuiClientBase_h


// Begin local includes

#include <ipcIdent.h>
#include <ipcClient.h>
#include <oslCGuiBase.h>



// Class definition

class oslKGuiClientBase
    :   public oslCGuiBase_MessageMethods,
        protected oslCGuiBase_ReturnMethods,
        private ipcClient
{
public:

    // Destructor.
    ~oslKGuiClientBase();

    // Methods for sending messages to the GUI.
    virtual int HandleEnableOASelection(const void*);
    virtual int HandleEnableOAPreselection(const void*);
    virtual int HandleEnableOADrag(const void*);
    virtual int HandleEnableRubberBand(const void*);

protected:

    // Constructor.
    oslKGuiClientBase();

private:

    // Copy constructor and assignment operator without definitions.
    oslKGuiClientBase(const oslKGuiClientBase&);
    oslKGuiClientBase& operator=(const oslKGuiClientBase&);

    // Invokes the action method for the specified reply message (sent by the
    // GUI).
    int CallMemFunc(
        ipcIdent,                      // Message ID.
        const void*                    // Argument for the action method.
    );

    // Data members.
    static const ipcIdent m_id;                     // Client ID.
    static const ipcClient::VehicleTblEntry* m_vt;  // Client vehicle table.
};


#endif  // oslKGuiClientBase_h