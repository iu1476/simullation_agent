/* -*- mode: c++ -*- */
#ifndef mdmCGuiBase_h
#define mdmCGuiBase_h


// Begin local includes
#include <ipcArchitecture.h>

// Message ID's.

#define MDMC_RENDERER_READY_EVENT ((TYP_FAC_Mot_mdm_srvr << 16) | 0x0001)


// Class definitions

class mdmCGuiBase_MessageMethods
{
public:

    // Destructor.
    virtual ~mdmCGuiBase_MessageMethods();

    // Method for handling messages sent to the GUI by the Kernel.
    virtual int HandleRendererReady(const void*) = 0;

protected:

    // Constructor.
    mdmCGuiBase_MessageMethods() {}

private:

    // Copy constructor and assignment operator without definitions.
    mdmCGuiBase_MessageMethods(const mdmCGuiBase_MessageMethods&);
    mdmCGuiBase_MessageMethods& operator=(const mdmCGuiBase_MessageMethods&);
};

class mdmCGuiBase_ReturnMethods
{
public:

    // Destructor.
    virtual ~mdmCGuiBase_ReturnMethods();

protected:

    // Constructor.
    mdmCGuiBase_ReturnMethods() {}

private:

    // Copy constructor and assignment operators without definitions.
    mdmCGuiBase_ReturnMethods(const mdmCGuiBase_ReturnMethods&);
    mdmCGuiBase_ReturnMethods& operator=(const mdmCGuiBase_ReturnMethods&);
};

class mdmCGuiBase
{

};


#endif  // mdmCGuiBase_h