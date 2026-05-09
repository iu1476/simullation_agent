/* -*- mode: c++ -*- */
#ifndef mdlExtensionSubject_h
#define mdlExtensionSubject_h

// Begin Local Includes
#include <typTypeTag.h>
#include <cowListString.h>
#include <clsUid.h>

class mdlExtension;
class QString;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

/// The template parameter does not do anything. except distinguish the
/// type.
template <class T, class Table> class mdlExtensionSubject
{
public:
    mdlExtensionSubject() {}

    Table& ConstGetInstanceTable() {
        return instanceTable;
    }

    /// Interface:
    static void RegisterExtension(const QString& name,
        const mdlExtension&);
    /// Register a prototype instance of an extension with a given name. 
    /// when the "Get" methods are called to retrieve the extenstion, if the
    /// extension does not exist in the instance table, the prototype
    /// will be copied in to the instance table.

    static void UnRegisterExtension(const QString& name);
    /// Remove the regisrtaion of an extension with a given name. 
    /// This method must be called for each extension be for the
    /// Extension Subject is Finalized. If this is not called it is possible
    /// that the code for the extension object will be unloaded 
    /// (during shutdown) befor the registration table is destroyed. If this
    /// happens the destructor of the regisration table will core dump.

    const mdlExtension& ConstGetExtension(const QString& name) const;
    /// Return a const reference to the Extension with the given name.
    /// If an extension does not exist with the name, and exception is
    /// is thrown.

    mdlExtension& GetExtension(const QString& name);
    /// Return a reference to the Extension with the given name.
    /// If an extension does not exist with the name, and exception is
    /// is thrown.

    inline void SetExtension(const QString& name, const mdlExtension& ext) {
        instanceTable.Insert(name, ext);
    }
    /// put a new extension in the instance table.

    cowListString RegisteredExtensionList();
    /// Returns the list of the names of the registered extensions.

    inline cowListString InstanceExtensionList() {
        return instanceTable.Keys();
    }
    /// Returns the list of the names extensions with actual instances.


    static void Initialize();
    static void Finalize();

    static typTypeTag TypeId();

protected:

    static Table* registrationTable;
    Table instanceTable;

public:

    // Messaging/Database interface
    mdlExtensionSubject(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    static const char* DBClassName();
    clsUid m_ClsUid;
};

#define MDLEXTENSIONSUBJECT_DECL(Type1, Table, Name)\
    typedef mdlExtensionSubject<Type1, Table> Name

#define MDLEXTENSIONSUBJECT_IMPL(Type1, Table, Name)                   \
    template <> typTypeTag mdlExtensionSubject<Type1,Table>::TypeId() { return TYP_TIX_ ## Name; } \
    template <> const char *mdlExtensionSubject<Type1,Table>::DBClassName() { return #Name; } \
    template class mdlExtensionSubject<Type1,Table>;\
    template class clsAbsTypeAdapter<Name>;\
    template class clsTypeAdapter<Name>;

#endif