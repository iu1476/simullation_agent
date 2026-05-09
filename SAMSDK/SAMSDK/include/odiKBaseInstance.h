/* -*- mode: c++ -*- */
#ifndef odiKBaseInstance_h
#define odiKBaseInstance_h

// Begin Local includes
#include <odiKTypes.h>

#include <odiKTypeTable.h>

#include <QString>
#include <cowListFloat.h>
#include <cowArrayCOW.h>

#include <odiKModelShortcut.h>
#include <odiKAssemblyShortcut.h>

#include <clsUid.h>
#include <clsxp1DArrayListFloat.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class odiKAssemblyInstance;

// Class definition for odiKBaseInstance

class odiKBaseInstance
{
public:

    virtual ~odiKBaseInstance();
    virtual odiKBaseInstance* Copy() const;

    const QString& InstanceName() const { return instanceName; }
    const QString& SourceName() const { return sourceName; }
    const cowListFloat& Transform() const { return transform; }

    const odiKModelShortcut& ModelShortcut() const { return modelSC; }

    const odiKBaseInstanceShortcut& InstanceShortcut() const 
    {
        return instanceSC;
    }

    virtual bool IsPartInstance() const;

    // These will throw exceptions if the instance is not the
    // correct type.
    const odiKPartInstance& ConstPartInstance() const;

    static typTypeTag TypeId();
    virtual typTypeTag DynTypeId() const;
    virtual QString TypeName() const;

public: // Database interface

    odiKBaseInstance(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

protected:

    odiKBaseInstance(const odiKModelShortcut& modelSC,
        const odiKAssemblyShortcut& assemblyParent,
        const QString& instanceName,
        const QString& sourceName,
        const cowListFloat& transform);
    odiKBaseInstance(const odiKBaseInstance&);

    // Model that holds rootAssembly, assemblyContainer & meshContainer.
    // Also provides database file index needed for API calls.
    odiKModelShortcut modelSC; // 8, 1

    // Assembly that holds this instance.
    odiKAssemblyShortcut assemblySC; // 40, 5

    // Shortcut to this instance
    odiKBaseInstanceShortcut instanceSC; // 72, 9

    // Name of this instance
    QString instanceName; // 104, 13; 112, 14

    // Name of source (Mesh or Assembly)
    QString sourceName; // 120, 15

    // Transform to apply to source
    clsxp1DArrayListFloat transform; // 136, 17

private:

    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(odiKBaseInstance, cowVirtual);

#endif // #ifndef odiKBaseInstance_h