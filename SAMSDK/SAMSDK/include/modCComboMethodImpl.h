/* -*- mode: c++ -*- */
#ifndef modCComboMethodImpl_h
#define modCComboMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethodImpl.h>
#include <cowListString.h> 

//
// Forward Declarations
//

//
// Class definition
//

class modCComboMethodImpl : public modCMethodImpl
{
public:
    // Constructors, Destructor
    modCComboMethodImpl(
        const cowListString&,
        int def,
        const QString&,
        int comboSize,
        bool setComboSize
    );

    ~modCComboMethodImpl();

    int  GetValue() const { return choice; };
    QString GetValueAsString() const { return choiceStr; }

    // reset the user data of an executing dialog step
    virtual void ResetData(const cowListString& resetVal, int choice) = 0;
protected:
    cowListString comboLabels; // 24
    int comboSize; // 56, 14
    bool setComboSize; // 60
    int choice;   // 64, 16 position of string selected 1 based
    QString choiceStr; // 72, 9; 80, 10
    QString aliasName; // 88, 11; 96, 12
};


#endif  // #ifdef modCComboMethodImpl_h