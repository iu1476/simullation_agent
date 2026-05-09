/* -*- mode: c++ -*- */

#ifndef basModCounter_h
#define basModCounter_h

// Begin Local Includes
#include <omiGetTimeOfDay.h>
#include <clsUid.h>
#include <typTypeTag.h>

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Class definition
//

// This counter class is used in to keep track of sequential hits to an mdb
// and ensure that a replace on the mdb is in the appropriate order relative 
// a fetch on the mdb.  It is also used to synch up changes to the input file
// relative to the last mdb change.

// This class is based on a simple counter rather than system time stamps 
// gotten when the mdb changed because the NT gettimeofday system function 
// does not have a high enough resolution.  A counter is fine for 
// determinig the relative order of hits to the database.

class basModCounter
{
private:
    static double accessCounter;  // global counter
    double modCounter;            // local member to keep track of relative 
                                  // hits to specific database

public:
    basModCounter();

    double ConstGetModCount() const { return modCounter; }
    void UpdateModCount();

    static typTypeTag TypeId();

public:

    // Messaging/Database interface
    basModCounter(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
private:

    clsUid m_ClsUid;
};

#endif  // #ifdef bas_ModCounter_h
