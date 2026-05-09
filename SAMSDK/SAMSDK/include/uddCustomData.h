/* -*- mode: c++ -*- */
#ifndef uddCustomData_h
#define uddCustomData_h

// Begin local includes
#include <cowMap.h>
#include <QString>
#include <ddrCustomData.h>
#include <uddCustomDataShortcut.h>
#include <clsUid.h>
#include <typTypeTag.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Forward declarations
class uddCustomData : public ddrCustomData
{
public:
    uddCustomData();
    ~uddCustomData();

    virtual ddrCustomData* Copy() const;

    void* RepositorySupport(const QString&);

    const QString& name() const { return m_customDataName; }

    void* GetPythonObject() { return m_pythonObject; }
    void SetPythonObject(void* rep);

    static void Initialize();
    static bool Initialized();

    // For dynamic casting only
    virtual typTypeTag DynTypeId() const;
    static typTypeTag  TypeId();

public: // Database interface
    uddCustomData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
    QString SerializeUserData() const;
    QString SerializeAppData() const;

    QString m_customDataName;
    void* m_pythonObject;
    QString m_appData, m_usrData;

    clsUid m_ClsUid;

    uddCustomData(const uddCustomData& copy);

    static bool m_initialized;
};


#endif