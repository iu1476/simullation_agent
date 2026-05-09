/* -*- mode: c++ -*- */
#ifndef mduKModule_h
#define mduKModule_h
//
// Includes
//

// Begin local includes

#include <QString>
#include <mduCModule.h>
#include <typArchCompEntry.h>
//
// Forward Declarations
//

class modCModeFactory;
//
// Class definition
//

class mduKModule : public mduCModule
{

public:

    // Destructor:

    virtual ~mduKModule();

private:

    // Copy constructor and operators with no definitions:

    mduKModule(const mduKModule&);
    mduKModule& operator=(const mduKModule&);
    int operator==(const mduKModule&) const;
    int operator!=(const mduKModule&) const;

public:

    // General interface for the module:

    virtual void Initialize();
    virtual void New();

    // Interface for data access:

    modCModeFactory* ModeFactory() const;
    const QString& Name() const;
    typArchCompEntry ComArchTableEntry() const;
    ushort ComArchFacility() const;
    typArchCompEntry KerArchTableEntry() const;
    ushort KerArchFacility() const;

protected:

    // Constructor:

    mduKModule(
        const QString&,	    // module name
        ushort,             // comArchFacility
        typArchCompEntry,  // comArchTableEntry
        ushort,             // kerArchFacility
        typArchCompEntry  // kerArchTableEntry
    );

    // Members:

    QString name;	// module name

    typArchCompEntry comArchTableEntry; // 16
    ushort comArchFacility; // 32, 8
    typArchCompEntry kerArchTableEntry; // 40
    ushort kerArchFacility; // 56, 14
    modCModeFactory* modeFactory; // 64, 8

};


//
// Inline methods
//

inline const QString& mduKModule::Name() const
{
    return name;
}

inline typArchCompEntry mduKModule::ComArchTableEntry() const
{
    return (comArchTableEntry);
}

inline ushort mduKModule::ComArchFacility() const
{
    return (comArchFacility);
}

inline typArchCompEntry mduKModule::KerArchTableEntry() const
{
    return (kerArchTableEntry);
}

inline ushort mduKModule::KerArchFacility() const
{
    return (kerArchFacility);
}

inline modCModeFactory* mduKModule::ModeFactory() const
{
    return (modeFactory);
}

#endif  // #ifdef mduKModule_h