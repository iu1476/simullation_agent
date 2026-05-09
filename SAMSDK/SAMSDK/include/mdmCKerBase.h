/* -*- mode: c++ -*- */
#ifndef mdmCKerBase_h
#define mdmCKerBase_h


// Begin local includes


#include <ipcArchitecture.h>


// Message ID's.

#define MDMC_RENDERER_READY_MSG       ((TYP_FAC_Job_mdm_srvr << 16) | 0x0001)
#define MDMC_DIRECT_MANIP_MSG         ((TYP_FAC_Job_mdm_srvr << 16) | 0x0002)
#define MDMC_DIRECT_MANIP_REQUEST_MSG ((TYP_FAC_Job_mdm_srvr << 16) | 0x0003)

#define MDMC_DIRECT_MANIP_REPLY_MSG   ((TYP_FAC_Job_mdm_clnt << 16) | 0x0001)


// Class definitions

class mdmCKerBase_MessageMethods
{
public:

    // Destructor.
    virtual ~mdmCKerBase_MessageMethods();

    // Methods for handling messages sent to the Kernel by the GUI.
    virtual int HandleMmgRendererReady( const void * ) = 0;
    virtual int HandleDirectManipulation( const void * ) = 0;
    virtual int HandleDirectManipulationRequest( const void * ) = 0;

protected:

    // Constructor.
    mdmCKerBase_MessageMethods() {}

private:

    // Copy constructor and assignment operator without definitions.
    mdmCKerBase_MessageMethods( const mdmCKerBase_MessageMethods & );
    mdmCKerBase_MessageMethods & operator=( const mdmCKerBase_MessageMethods & );
};

class mdmCKerBase_ReturnMethods
{
public:

    // Destructor.
    virtual ~mdmCKerBase_ReturnMethods();

protected:

    // Constructor.
    mdmCKerBase_ReturnMethods() {}

    // Methods for handling reply messages sent to the GUI by the Kernel.
    virtual int HandleDirectManipulationReply( const void * ) = 0; 

private:

    // Copy constructor and assignment operators without definitions.
    mdmCKerBase_ReturnMethods( const mdmCKerBase_ReturnMethods & );
    mdmCKerBase_ReturnMethods & operator=( const mdmCKerBase_ReturnMethods & );
};

class mdmCKerBase
{
};


#endif  // mdmCKerBase_h
