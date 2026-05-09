/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: sesGOdbProxy.h
//
// Description:
//
//    This file contains the definition of the sesGOdbProxy class.
//    This class defines a static interface for registering, unregistering,
//    and quering interface object data from the ODB. 
//
//
// Author: Ian Stevenson
//
// Creation Date: Oct. 2, 1997
//

#ifndef sesGOdbProxy_h
#define sesGOdbProxy_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <qryGProxy.h>

#include <sesGCurrentViewProxy.h>

#include <cowListInt.h>
#include <cowListString.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

class sesGOdbProxy : public qryGProxy
{
public:
    // Used if querying on a specific ODB in the repository.
    sesGOdbProxy( const QString  &fileName );
    ~sesGOdbProxy();
 
    int CurrentViewport() const { return  vpId; }
    QString CurrentViewportName() const { return  vpName; }

    // Returns either the filename used to construct the proxy or
    // the current viewport's ODB filename.
    QString  FileName();

    // Access methods
    QString      GetAnalysisVersion();
    QString      GetAnalysisProduct();
    QString      GetCreateTime();
    QString      GetModifyTime();

private:
    QString  fileName;
    QString  vpName;
    int  vpId;

    void  ResetProxy();

    // Copy constructor and operators with no definitions:
    sesGOdbProxy( const sesGOdbProxy & );
    sesGOdbProxy & operator=( const sesGOdbProxy & );
    int operator==( const sesGOdbProxy & ) const;
    int operator!=( const sesGOdbProxy & ) const;
};

#endif  // #ifdef sesGOdbProxy_h
