/* -*- mode: c++ -*- */
#ifndef oslCGuiBase_h
#define oslCGuiBase_h


// Begin local includes
#include <ipcArchitecture.h>


// Message ID's.

#define OSLC_ENABLE_SELECTION_EVENT    ((TYP_FAC_Mot_osl_srvr << 16) | 0x0001)
#define OSLC_ENABLE_PRESELECTION_EVENT ((TYP_FAC_Mot_osl_srvr << 16) | 0x0002)
#define OSLC_ENABLE_DRAG_EVENT         ((TYP_FAC_Mot_osl_srvr << 16) | 0x0003)
#define OSLC_ENABLE_RUBBERBAND_EVENT   ((TYP_FAC_Mot_osl_srvr << 16) | 0x0004)


// Class definitions

class oslCGuiBase_MessageMethods
{
public:

    // Destructor.
    virtual ~oslCGuiBase_MessageMethods();

    // Methods for handling messages sent to the GUI by the Kernel.
    virtual int HandleEnableOASelection( const void * ) = 0;
    virtual int HandleEnableOAPreselection( const void * ) = 0;
    virtual int HandleEnableOADrag( const void * ) = 0;
    virtual int HandleEnableRubberBand( const void * ) = 0;

protected:

    // Constructor.
    oslCGuiBase_MessageMethods() {}

private:

    // Copy constructor and assignment operator without definitions.
    oslCGuiBase_MessageMethods( const oslCGuiBase_MessageMethods & );
    oslCGuiBase_MessageMethods & operator=( const oslCGuiBase_MessageMethods & );
};

class oslCGuiBase_ReturnMethods
{
public:

    // Destructor.
    virtual ~oslCGuiBase_ReturnMethods();

protected:

    // Constructor.
    oslCGuiBase_ReturnMethods() {}

private:

    // Copy constructor and assignment operators without definitions.
    oslCGuiBase_ReturnMethods( const oslCGuiBase_ReturnMethods & );
    oslCGuiBase_ReturnMethods & operator=( const oslCGuiBase_ReturnMethods & );
};

class oslCGuiBase
{

};


#endif  // oslCGuiBase_h
