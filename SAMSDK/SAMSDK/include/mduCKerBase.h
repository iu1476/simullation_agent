/* -*- mode: c++ -*- */
#ifndef mduCKerBase_h
#define mduCKerBase_h

//
// Includes
//
// Begin local includes
//
// Forward Declarations
//

class mduCKerBase;

//
// Class definition - mduCKerBase
//

class mduCKerBase_MessageMethods
{
public:
    // destructor

    virtual ~mduCKerBase_MessageMethods();

    //  Virtual method declarations for role methods 
    //  that are the targets of send.

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    mduCKerBase_MessageMethods();

private:

    // copy and assignment not provided
    // explicitly not provided
    mduCKerBase_MessageMethods(const mduCKerBase_MessageMethods&);                            

    // explicitly not provided
    mduCKerBase_MessageMethods& operator=(const mduCKerBase_MessageMethods&);
};

class mduCKerBase_ReturnMethods
{
public:

    // destructor

    virtual ~mduCKerBase_ReturnMethods();

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    mduCKerBase_ReturnMethods();

private:

    // copy and assignment not provided

    // explicitly not provided
    mduCKerBase_ReturnMethods(const mduCKerBase_ReturnMethods&);                                         

    // explicitly not provided
    mduCKerBase_ReturnMethods& operator=(const mduCKerBase_ReturnMethods&);

};

class mduCKerBase
{
    //  Really above classes should be nested in here.  However due to
    //  virtual inheritance of nested classes this was not possible.
};

#endif /*mduCKerBase_h*/
