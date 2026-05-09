/*-*- mode: c++ -*-*/
#ifndef modCStepStateInfo_h
#define modCStepStateInfo_h

// Begin local includes
#include <omuPrimString.h>
#include <cowListInt.h>
#include <clsxpListInt.h>
#include <mdmCMouseInfo.h>
#include <omuPrimTuple.h>
#include <typTypeTag.h>
#include <clsUid.h>
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Forward Declarations.
//
enum modCStateEnm
{
    DONE,
    VALCHANGE
};

enum modCDataEnm 
{
    SCALAR,
    POSITION,
    CHOICE,
    DIALOG,
    TOGGLE
};
//////// class modCStepStateInfo ////////
class modCStepStateInfo
{
public:
    virtual ~modCStepStateInfo();
    
    // Data Access functions
    int MethodId() const { return methodId; }
    modCStateEnm State() const { return state; }
    modCDataEnm DataType() const { return dataType; }

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    bool IsA(typTypeTag) const;
protected:
    // Constructors -- protected since just base for derived messages
    modCStepStateInfo(int _m, modCStateEnm _s, modCDataEnm _d)
        :   methodId(_m), state(_s), dataType(_d) 
    {

    }

private:

    int methodId; // 8, 2
    modCStateEnm state; // 12, 3
    modCDataEnm dataType; // 16, 4

public:

    // Messaging/Database interface
    modCStepStateInfo(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};

class modCStepStateScalarInfo : public modCStepStateInfo
{
public:

    // Constructor
    modCStepStateScalarInfo(int methodId, modCStateEnm _s, omuPrimString _txt)
        :   text(_txt), modCStepStateInfo(methodId, _s, SCALAR)
    {

    }

    // Destructor  -- virtual
    virtual ~modCStepStateScalarInfo();

    // Get data functions
    omuPrimString Text() const { return text; }

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    omuPrimString text; // 32
public:
    // Messaging/Database interface
    modCStepStateScalarInfo(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

class modCStepStatePositionInfo : public modCStepStateInfo
{
public:

    // Constructor
    modCStepStatePositionInfo(int methodId, modCStateEnm _s, const mdmCMouseInfo& _pos)
        :   position(_pos), modCStepStateInfo(methodId, _s, POSITION) 
    {

    }
    // Destructor  -- virtual
    virtual ~modCStepStatePositionInfo();
    // Get data functions
    const mdmCMouseInfo* Position() const { return &position; }
    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
private:
    mdmCMouseInfo position;
public:
    // Messaging/Database interface
    modCStepStatePositionInfo(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};

class modCStepStateChoiceInfo : public modCStepStateInfo
{
public:
    // Constructor
    modCStepStateChoiceInfo(int methodId, modCStateEnm _s, int  _choice)
        :   choice(_choice), 
            modCStepStateInfo(methodId, _s, CHOICE) 
    {

    }

    // Destructor  -- virtual
    virtual ~modCStepStateChoiceInfo();

    // Get data functions
    int Choice() const { return choice; }
    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
private:
    int choice;
public:
    // Messaging/Database interface
    modCStepStateChoiceInfo(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
private:
    clsUid m_ClsUid;
};

class  modCStepStateToggleInfo : public modCStepStateInfo
{
public:

    // Constructor
    modCStepStateToggleInfo(int methodId, modCStateEnm _s, cowListInt  _toggleState)
        :   toggleState(clsxpListIntFromCow(_toggleState)), 
            modCStepStateInfo(methodId, _s, TOGGLE) 
    {

    }

    // Destructor  -- virtual
    virtual ~modCStepStateToggleInfo();

    // Get data functions
    cowListInt ToggleState() const { return toggleState; }

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    clsxpListInt  toggleState;

public:
    // Messaging/Database interface
    modCStepStateToggleInfo(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
private:
    clsUid m_ClsUid;
};

class modCStepStateDialogInfo : public modCStepStateInfo
{
public:

    // Constructor
    modCStepStateDialogInfo(int methodId, modCStateEnm _s, const omuPrimTuple& _dialog)
        :   dialogVal(_dialog), modCStepStateInfo(methodId, _s, DIALOG) 
    {

    }

    // Destructor  -- virtual
    virtual ~modCStepStateDialogInfo();

    // Get data functions
    const omuPrimTuple& DialogVal() const { return dialogVal; }

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    omuPrimTuple dialogVal;
public:
    // Messaging/Database interface
    modCStepStateDialogInfo(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
private:
    clsUid m_ClsUid;
};
#endif /* modCStepStateInfo_h */