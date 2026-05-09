/*   -*- mode: c++ -*-   */
#ifndef ajbCMessage_h
#define ajbCMessage_h
// Includes

// Begin local includes

#include <clsxo1DArrayList.h>
#include <omuPrimEnum.h>
#include <omuPrimStrDictionary.h>

#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


// Class definitions

class ajbCMessage
{
public:

    ajbCMessage();
    ajbCMessage* Copy() const;

    bool operator==(const ajbCMessage&) const;
    bool operator!=(const ajbCMessage&) const;

    // Enums

    enum MessageEnm
    {
        ANY_JOB, ANY_MESSAGE_TYPE,
        JOB_SUBMITTED, JOB_ABORTED, CHECK_SUBMITTED,
        STARTED, HEADING, ODB_FILE,
        WARNING, ERROR, INTERRUPTED,
        ABORTED, COMPLETED,
        STEP, ITERATION,
        ODB_FRAME, END_STEP,
        STATE_FRAME, STATUS, MONITOR_DATA,
        JOB_INTERRUPTED, JOB_COMPLETED,
        SIMULATION_STARTED, SIMULATION_ABORTED, SIMULATION_COMPLETED,
        SIMULATION_INTERRUPTED, MEMORY_ESTIMATE
    };

    // Data members

    MessageEnm type;
    omuPrimStrDictionary data;

    // Static data members

    static const char* constructorCmd();
    static const char* typeCmd();
    static const char* dataCmd();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    ajbCMessage(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


// Map message enums to strings

typedef omuPrimEnum<ajbCMessage::MessageEnm, 1> ajbCMessageConst;

// List of messages

CLSxo1DARRAYLIST_DECL(ajbCMessage, ajbCListMessage)


#endif /* ajbCMessage_h */