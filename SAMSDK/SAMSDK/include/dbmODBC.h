/* -*- mode: c++ -*- */
#ifndef dbmODBC_h
#define dbmODBC_h

//
// Forward Declarations
//

class dbmODBC;
class dbmSOmemFilter;
class dbmSOmemBuffer;
class dbmSIcompressedMemFilter;

//
// Includes
//

// Begin local includes

#include <dbmOOID.h>
#include <QString>
#include <cowListInt.h>
#include <QFileInfo>

//
// Constants
//
//

//
// Class definition
//

class dbmODBC
{
public:

//
// Member functions
//

    // open a database, given a name, return root oid
    virtual dbmOOID Open(const QString&) = 0;

    // close the db opened by open
    virtual void          Close() = 0;

    // clear the loaded oids
    virtual void          ClearLoadedOIDs() = 0;
    //Delete the Loaded oid
    virtual void DeleteLoadedOID(const dbmOOID&)=0;

    // is the client associated with an open database file?
    virtual bool DatabaseIsOpen() const = 0;

    // object I/O functions
    virtual void Delete(const dbmOOID&) = 0;

    // Now used by Phase0
   
    virtual void InitStoreTransaction(const dbmOOID&,dbmSOmemBuffer*&) =0;
    virtual void CommitStoreTransaction() =0;

    // Phase0 needs this
    virtual void Load(const dbmOOID&, dbmSIcompressedMemFilter*&) = 0;

    // is the object in the db?
    virtual bool Find(const dbmOOID&) = 0;

    // special SaveAs which copies objects from an existing db to
    // a new one created with the passed filename
    virtual bool SaveAs(const QString& filename) = 0;


    virtual void SaveAsLeftOIDs() =0;

    // return the file path associated with the database
    virtual QFileInfo GetDatabasePath() const = 0;

    virtual void SetDatabasePath(const QFileInfo&) = 0;

    // transaction-ops
    virtual void          BeginTransaction() = 0;
    virtual void          CommitTransaction() = 0;
    virtual void          AbortTransaction() = 0;

    // write the root entry which can only be an OID
    virtual void          StoreRootEntry(const dbmOOID& oid) = 0;

    // get the root entry (which is an OID pointing to the root object)
    virtual dbmOOID      GetRootEntry() = 0;

    // write the MDBVersion number to the database
    virtual void       StoreVersionNumber(int v) = 0;

    // return MDBVersion number from database
    virtual int        GetVersionNumber() = 0;

    // return MDBVersion number from database
    virtual int        GetMajorVersion() = 0;

    // return MDBVersion number from database
    virtual int        GetMinorVersion() = 0;

    // return MDBVersion number from database
    virtual int        GetUpdateVersion() = 0;

    // return MDBVersion number from database
    virtual int        GetReleaseType() = 0;

    //store release numbers
    virtual void StoreReleaseNumbers(int relType = -1)=0;
 
    //read release numbers from database
    virtual void GetReleaseNumbers() =0;
   
    // write the history of versions to the database
    virtual void StoreVersionList(const cowListInt &versionList) =0;

    // get the history of versions from the database
    virtual cowListInt GetVersionList(void)  =0;

    // virtual destructor so derived client can cleanup after itself
    virtual ~dbmODBC();

    // to make dbm_Client forceload dbmODBC.o
    static void forceLoad();
};

#endif  // #ifdef dbmODBC_h


