/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odpKSessionFragment.h
// 
// Description:
//
//     
//

#ifndef odpKSessionFragment_h
#define odpKSessionFragment_h

//
// Begin Local Includes
//
#include <sesKSessionFragment.h>

//
// SECTION: Class definition
//
class odpKSessionFragment : public sesKSessionFragment
{
public:
    odpKSessionFragment();
    ~odpKSessionFragment();


    omuPrimitive* Copy() const;

    //////////////////////////////////////////////////////////////
    //
    // Methods
    //
    omuPrimitive* OpenODB(omuArguments&);
    omuPrimitive* OpenODBs(omuArguments&);
    omuPrimitive* CreateODB(omuArguments&);
    omuPrimitive* CreateScratchODB(omuArguments&);
    omuPrimitive* UpgradeODB(omuArguments&);
    omuPrimitive* UpgradeODBRequired(omuArguments&);
    omuPrimitive* GetODBUpToDateStatus(omuArguments&);
    omuPrimitive* GetOdbSchema(omuArguments&);

    omuPrimitive* importHDF5FileNewOdb(omuArguments&);

    omuPrimitive* SaveOdb(omuArguments&);
    
    //////////////////////////////////////////////////////////////
    //
    // Members
    //
    omuPrimitive* GetODB();
    omuPrimitive* GetScratchODB();
    omuPrimitive* GetODBData();

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(
        const QString&,
        const QString&,
        omuArguments&
    ) const;
protected:

private:

};

#endif  // #ifdef odpKSessionFragment_h
