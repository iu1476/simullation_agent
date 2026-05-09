/* -*- mode: c++ -*- */
#ifndef mduCGuiBase_h
#define mduCGuiBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/

// Begin local includes

//  no longer sending this message
//#define MDUC_MODULE_LOADED_EVENT_MSG   ((TYP_FAC_Mot_mdu_srvr << 16) | 0x0001)


//
// Class definition - mduCGuiBase
//

class mduCGuiBase_MessageMethods
{
public:
    // destructor

    virtual ~mduCGuiBase_MessageMethods();

    //  Virtual method declarations for role methods 
    //  that are the targets of send.

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    mduCGuiBase_MessageMethods();

private:

    // copy and assignment not provided

    // explicitly not provided
    mduCGuiBase_MessageMethods(const mduCGuiBase_MessageMethods&);

    // explicitly not provided
    mduCGuiBase_MessageMethods& operator=(const mduCGuiBase_MessageMethods&);};

class mduCGuiBase_ReturnMethods
{
public:

    // destructor
    virtual ~mduCGuiBase_ReturnMethods();

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    mduCGuiBase_ReturnMethods();

private:

    // copy and assignment not provided
    
    // explicitly not provided
    mduCGuiBase_ReturnMethods(const mduCGuiBase_ReturnMethods&);

    // explicitly not provided
    mduCGuiBase_ReturnMethods& operator=(const mduCGuiBase_ReturnMethods&);

};
class mduCGuiBase
{

    //  Really above classes should be nested in here.  However due to
    //  virtual inheritance of nested classes this was not possible.

};

#endif /*mduCGuiBase_h*/
