/* -*- mode: c++ -*- */
#ifndef gdyReinforcement_h
#define gdyReinforcement_h

// Begin local includes
#include <clsxoMap.h>
#include <clsxo1DArrayList.h>
#include <QString>
#include <typTypeTag.h>
#include <cowList.h>
#include <clsUid.h>

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class gdyReinforcement
{
public:
    gdyReinforcement(int setId, const QString& name);
    gdyReinforcement(int setId, const QString& name, bool isSkin);
    gdyReinforcement() {};
    ~gdyReinforcement() {};

    int setId; // 8, 2
    QString name; // 16, 2; 24, 3
    bool isSkin; // 32

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public:

    // Messaging/Database interface
    gdyReinforcement(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

CLSxo1DARRAYLIST_DECL(gdyReinforcement, gdyReinforcementArray);
CLSxoMAP_ITER_DECL(int, gdyReinforcementArray, gdyReinforcementTable);

// The following declaration is for an additional cow list since we chose
// to use the cowKeys and cowValues methods in a class template rather then
// as function templates.
COWLIST_DECL(gdyReinforcementArray, gdyReinforcementArrayLST);


#endif // #ifdef gdyReinforcement_h