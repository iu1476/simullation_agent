/* -*- mode: c++ -*- */
#ifndef oslGKerClientBase_h
#define oslGKerClientBase_h


// Begin local includes

#include <ipcIdent.h>
#include <ipcClient.h>
#include <oslCKerBase.h>



// Class definitions

class oslGKerClientBase
    :   public oslCKerBase_MessageMethods,
        protected oslCKerBase_ReturnMethods,
        private ipcClient
{
public:

    // Destructor.
    ~oslGKerClientBase();

    // Methods for sending messages to the Kernel.
    virtual int HandleEnableOASelection(const void*);
    virtual int HandleEnableOAPreselection(const void*);
    virtual int HandleEnableOADrag(const void*);
    virtual int HandleEnableRubberBand(const void*);
    virtual int HandleChangeOASelectionFilter(const void*);
    virtual int HandleChangeOASelectionOption(const void*);
    virtual int HandleClearOASelections(const void*);

protected:

    // Constructor.
    oslGKerClientBase();

private:

    // Copy constructor and assignment operator without definitions.
    oslGKerClientBase(const oslGKerClientBase&);
    oslGKerClientBase& operator=(const oslGKerClientBase&);

    // Invokes the action method for the specified reply message (sent by the
    // Kernel).
    int CallMemFunc(
        ipcIdent,                      // Message ID.
        const void*                    // Argument for the action method.
    );

    // Data members.
    static const ipcIdent m_id;                      // Client ID.
    static const ipcClient::VehicleTblEntry* m_vt;   // Client vehicle table.
};


#endif  // oslGKerClientBase_h