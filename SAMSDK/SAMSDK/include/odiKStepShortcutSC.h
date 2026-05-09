#ifndef odiKStepShortcutSC_h
#define odiKStepShortcutSC_h

// Begin local includes
#include <dbcOldClassVersion.h>
#include <typTypeTag.h>

class kprCStepIMPLSC_203
    : public dbcOldClassVersion
{
public:
    static typTypeTag TypeId();
    void InitializeMetadata( clsClassRegistrar& reg );
    void ClassesToDelete( dbcDatabaseConverter &dbc );
    void ClassesToRename( dbcDatabaseConverter &dbc );
};

class odiKStepShortcut_203
    : public dbcOldClassVersion
{
public:
    static typTypeTag TypeId();
    void InitializeMetadata( clsClassRegistrar& reg );
    void ClassesToDelete( dbcDatabaseConverter &dbc );
    void ClassesToRename( dbcDatabaseConverter &dbc );
    void TablesToRename( dbcDatabaseConverter &dbc );
};

class odiKStepInStepContainerShortcut_203
    : public dbcOldClassVersion
{
public:
    static typTypeTag TypeId();
    void InitializeMetadata( clsClassRegistrar& reg );
    void ClassesToDelete( dbcDatabaseConverter &dbc );
    void ClassesToRename( dbcDatabaseConverter &dbc );
    void TablesToRename( dbcDatabaseConverter &dbc );
};

class kprCStepContainerIMPLSC_203
    : public dbcOldClassVersion
{
public:
    static typTypeTag TypeId();
    void InitializeMetadata( clsClassRegistrar& reg );
    void ClassesToDelete( dbcDatabaseConverter &dbc );
    void ClassesToRename( dbcDatabaseConverter &dbc );
};

class odiKStepContainerShortcut_203
    : public dbcOldClassVersion
{
public:
    static typTypeTag TypeId();
    void InitializeMetadata( clsClassRegistrar& reg );    
    void ClassesToDelete( dbcDatabaseConverter &dbc );
    void ClassesToRename( dbcDatabaseConverter &dbc );
    void TablesToRename( dbcDatabaseConverter &dbc );
};

class odiKStepContainerInModelShortcut_203
    : public dbcOldClassVersion
{
public:
    static typTypeTag TypeId();
    void InitializeMetadata( clsClassRegistrar& reg );
    void ClassesToDelete( dbcDatabaseConverter &dbc );
    void ClassesToRename( dbcDatabaseConverter &dbc );
    void TablesToRename( dbcDatabaseConverter &dbc );
};

#endif
