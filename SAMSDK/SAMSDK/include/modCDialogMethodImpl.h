/* -*- mode: c++ -*- */
#ifndef modCDialogMethodImpl_h
#define modCDialogMethodImpl_h

//
// Begin Local Includes
//
#include <modCMethodImpl.h>
#include <QString>
#include <omuPrimTuple.h>

//
// Forward Declarations
//
class modCDialogMethodImpl;

//
// Class definition
//

class modCDialogMethodImpl : public modCMethodImpl
{
public:
    // Constructors, Destructor
    modCDialogMethodImpl(
        const QString& _dbName, //name of dialog box to be created by mode factory
        const omuPrimTuple& _init   // dialog box initial values
    );

    ~modCDialogMethodImpl();

    const omuPrimTuple& GetValues() { return values; };

    // reset the user data of an executing dialog step
    virtual void ResetData(const  omuPrimTuple& resetVal) = 0;

protected:
    omuPrimTuple values;        // 24 dialog box data
    QString dbName;        // 184, 23; 192, 24 dialog box name
    omuPrimTuple initValues;    // 200 dialog box initial data
};

#endif  // #ifdef modCDialogMethodImpl_h
