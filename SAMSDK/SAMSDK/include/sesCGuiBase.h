/* -*- mode: c++ -*- */
#ifndef sesCGuiBase_h
#define sesCGuiBase_h

//
// Forward Declarations
//

class sesCGuiBase;

//
// Includes
//
// Begin local includes
#include <ipcArchitecture.h>
//
// Define message ids.
//
#define SESC_REC_NAME_CHANGE_MSG   		((TYP_FAC_Mot_ses_srvr << 16) | 0x0001)

//
// Class definition - sesCGuiBase
//

class sesCGuiBase_MessageMethods
{
public:
    // destructor

    virtual ~sesCGuiBase_MessageMethods();

    //  Virtual method declarations for role methods 
    //  that are the targets of send.


    virtual int RecNameChange(const  void*) = 0;

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    sesCGuiBase_MessageMethods();

private:

    // copy and assignment not provided

    // explicitly not provided
    sesCGuiBase_MessageMethods(const sesCGuiBase_MessageMethods&);

    // explicitly not provided
    sesCGuiBase_MessageMethods& operator=(const sesCGuiBase_MessageMethods&);
};

class sesCGuiBase_ReturnMethods
{
public:

    // destructor
    virtual ~sesCGuiBase_ReturnMethods();

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base
    sesCGuiBase_ReturnMethods();

private:

    // copy and assignment not provided

    // explicitly not provided
    sesCGuiBase_ReturnMethods(const sesCGuiBase_ReturnMethods&);

    // explicitly not provided
    sesCGuiBase_ReturnMethods& operator=(const sesCGuiBase_ReturnMethods&);

};
class sesCGuiBase
{

    //  Really above classes should be nested in here.  However due to
    //  virtual inheritance of nested classes this was not possible.

};

#endif /*sesCGuiBase_h*/