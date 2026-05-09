/* -*- mode: c++ -*- */
#ifndef oslCKerBase_h
#define oslCKerBase_h


// Begin local includes

#include <ipcArchitecture.h>


// Message ID's.

#define OSLC_ENABLE_SELECTION_MSG    ((TYP_FAC_Job_osl_srvr << 16) | 0x0001)
#define OSLC_ENABLE_PRESELECTION_MSG ((TYP_FAC_Job_osl_srvr << 16) | 0x0002)
#define OSLC_ENABLE_DRAG_MSG         ((TYP_FAC_Job_osl_srvr << 16) | 0x0003)
#define OSLC_ENABLE_RUBBERBAND_MSG   ((TYP_FAC_Job_osl_srvr << 16) | 0x0004)
#define OSLC_CHANGE_SEL_FILTER_MSG   ((TYP_FAC_Job_osl_srvr << 16) | 0x0005)
#define OSLC_CHANGE_SEL_OPTION_MSG   ((TYP_FAC_Job_osl_srvr << 16) | 0x0006)
#define OSLC_CLEAR_SELECTIONS_MSG    ((TYP_FAC_Job_osl_srvr << 16) | 0x0007)


// Class definitions

class oslCKerBase_MessageMethods
{
public:

    // Destructor.
    virtual ~oslCKerBase_MessageMethods();

    // Methods for handling messages sent to the Kernel by the GUI.
    virtual int HandleEnableOASelection(const void*) = 0;
    virtual int HandleEnableOAPreselection(const void*) = 0;
    virtual int HandleEnableOADrag(const void*) = 0;
    virtual int HandleEnableRubberBand(const void*) = 0;
    virtual int HandleChangeOASelectionFilter(const void*) = 0;
    virtual int HandleChangeOASelectionOption(const void*) = 0;
    virtual int HandleClearOASelections(const void*) = 0;

protected:

    // Constructor.
    oslCKerBase_MessageMethods() {}

private:

    // Copy constructor and assignment operator without definitions.
    oslCKerBase_MessageMethods(const oslCKerBase_MessageMethods&);
    oslCKerBase_MessageMethods& operator=(const oslCKerBase_MessageMethods&);
};

class oslCKerBase_ReturnMethods
{
public:

    // Destructor.
    virtual ~oslCKerBase_ReturnMethods();

protected:

    // Constructor.
    oslCKerBase_ReturnMethods() {}

private:

    // Copy constructor and assignment operators without definitions.
    oslCKerBase_ReturnMethods(const oslCKerBase_ReturnMethods&);
    oslCKerBase_ReturnMethods& operator=(const oslCKerBase_ReturnMethods&);
};

class oslCKerBase
{

};


#endif  // oslCKerBase_h
