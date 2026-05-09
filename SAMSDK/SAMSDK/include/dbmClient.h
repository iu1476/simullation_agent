/* -*- mode: c++ -*- */
#ifndef dbmClient_h
#define dbmClient_h

//
// Forward Declarations
//

class dbmSOmemFilter;
class dbmSOmemBuffer;
class dbmSIcompressedMemFilter;

//
// Includes
//

// Begin local includes

#include <dbmODBC.h>
#include <dbmOOID.h>
#include <QString>
#include <cowListInt.h>
#include <omiSingleton.h>

//
// Class definition
//

class dbmClient : public omiSingleton<dbmClient>
{
    friend class omiSingleton<dbmClient>;
    dbmClient();
    //
    // Member functions
    //
public:
    ~dbmClient();

    // open a database, given a name
    dbmOOID Open(const QString& s)
    {
        return impl_->Open(s);
    }

    // close the db opened by open
    void Close()
    {
        impl_->Close();
    }

    // clear the loaded oids
    void ClearLoadedOIDs()
    {
        impl_->ClearLoadedOIDs();
    }

    // Delete the loaded oid
    void DeleteLoadedOID(const dbmOOID& oid)
    {
        impl_->DeleteLoadedOID(oid);
    }

    // is the client associated with an open database file?
    bool DatabaseIsOpen() const
    {
        return impl_->DatabaseIsOpen();
    }

    // object I/O functions
    void Delete(const dbmOOID& oid)
    {
        impl_->Delete(oid);
    }


    void InitStoreTransaction(const dbmOOID& oid, dbmSOmemBuffer*& ofilt)
    {
        impl_->InitStoreTransaction(oid, ofilt);
    }
    void CommitStoreTransaction()
    {
        impl_->CommitStoreTransaction();
    }

    void Load(const dbmOOID& oid, dbmSIcompressedMemFilter*& ifilt)
    {
        impl_->Load(oid, ifilt);
    }

    // is the object in the db?
    bool Find(const dbmOOID& oid)
    {
        return impl_->Find(oid);
    }

    // write the root entry which can only be an OID
    void StoreRootEntry(const dbmOOID& oid)
    {
        impl_->StoreRootEntry(oid);
    }

    // get the root entry (which is an OID pointing to the root object)
    dbmOOID GetRootEntry()
    {
        return impl_->GetRootEntry();
    }

    // write the MDBVersion number to the database
    void StoreVersionNumber(int v)
    {
        impl_->StoreVersionNumber(v);
    }

    // return MDBVersion number from database
    int        GetVersionNumber()
    {
        return impl_->GetVersionNumber();
    }

    //write the application release number on database
    void StoreReleaseNumbers()
    {
        impl_->StoreReleaseNumbers();
    }

    //read application release numbers from database
    void GetReleaseNumbers()
    {
        impl_->GetReleaseNumbers();
    }

    // return major release number from database
    int GetMajorVersion()
    {
        return impl_->GetMajorVersion();
    }

    // return minor release number from database
    int GetMinorVersion()
    {
        return impl_->GetMinorVersion();
    }

    // return update number from database
    int        GetUpdateVersion()
    {
        return impl_->GetUpdateVersion();
    }

    // return preRelease flag from database
    int  GetReleaseType()                // has same values as 
    {
        return impl_->GetReleaseType();
    }  // utl_VersionTypeEnum

// write the history of versions to the database
    void StoreVersionList(const cowListInt& versionList)
    {
        impl_->StoreVersionList(versionList);
    }

    // get the history of versions from the database
    cowListInt GetVersionList(void) const
    {
        return impl_->GetVersionList();
    }

    // special SaveAs which copies objects from an existing db to
    // a new one created with the passed filename
    bool       SaveAs(const QString& filename)
    {
        return impl_->SaveAs(filename);
    }

    void SaveAsLeftOIDs()
    {
        impl_->SaveAsLeftOIDs();
    }

    // return the file path associated with the database
    QFileInfo GetDatabasePath() const
    {
        return impl_->GetDatabasePath();
    }

    void SetDatabasePath(const QFileInfo& path)
    {
        impl_->SetDatabasePath(path);
    }

    // return the file basename associated with the database
    QString  GetDataBaseName() const
    {
        return DatabaseIsOpen() ? GetDatabasePath().baseName() : QString();
    }

    // transaction-ops
    void BeginTransaction()
    {
        impl_->BeginTransaction();
    }

    void CommitTransaction()
    {
        impl_->CommitTransaction();
    }

    void AbortTransaction()
    {
        impl_->AbortTransaction();
    }

    // construction function for an OID
    dbmOOID OIDCtor() { return oidCtor(); }

private:
    dbmODBC* impl_;

    dbmOOID(*oidCtor) ();

    // explicitly not provided
    dbmClient(const dbmClient&);
    dbmClient& operator=(const dbmClient&);

};

#endif  // #ifdef dbmClient_h