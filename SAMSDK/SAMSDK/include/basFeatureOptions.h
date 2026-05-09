/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//    This class stores the options associated with part or assembly features

#ifndef basFeatureOptions_h
#define basFeatureOptions_h

// Begin local includes
#include <typTypeTag.h>
#include <clsUid.h>

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class basFeatureOptions
{
public:
    basFeatureOptions();
    virtual ~basFeatureOptions();

    bool autoRegenerate;
    bool checkSelfIntersections;
    bool autoCaching;
    int maxNumStates;
    int minSpacingBetweenStates;
    bool keepBoundaries; // not saved to database
    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    basFeatureOptions(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef bas_FeatureOptions_h

