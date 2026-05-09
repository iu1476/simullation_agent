/* -*- mode: c++ -*- */
#ifndef dbmDDBC_h
#define dbmDDBC_h

//
// Forward Declarations
//

class dbmDDBC;
class dbmSOmemBuffer;
class dbmSIcompressedMemFilter;

//
// Includes
//


// Begin local includes

#include <dbmODBC.h>
#include <cowListInt.h>
#include <dbmDMapOID2DfmRef.h>
#include <dbmDListOID.h>

class DfmDatabase;

//
// Constants
//

//
// Class definition
//



class dbmDDBC : public dbmODBC
{
public:

    //
    // Constructors, Destructor
    //
    dbmDDBC();

    //
    // Member functions
    //
    // open a database, given a name
    virtual dbmOOID Open(const QString&);

    // close the db opened by open
    virtual void Close();

    //
    virtual void ClearLoadedOIDs();
    virtual void DeleteLoadedOID(const dbmOOID& oid);

    // is the client associated with an open database file?
    virtual bool DatabaseIsOpen() const;

    // object I/O functions
    virtual void Delete(const dbmOOID&);

    // Now used by Phase0 and Phase1
    virtual void InitStoreTransaction(const dbmOOID&,dbmSOmemBuffer*&);
    virtual void CommitStoreTransaction();

    // Phase0 needs this
    virtual void Load(const dbmOOID&, dbmSIcompressedMemFilter*&);

    // is the object in the db?
    virtual bool Find(const dbmOOID&);

    // write the root entry which can only be an OID
    virtual void StoreRootEntry(const dbmOOID& oid);

    // get the root entry (which is an OID pointing to the root object)
    virtual dbmOOID GetRootEntry();

    // write the MDBVersion number to the database
    virtual void StoreVersionNumber(int v);

    //write the release numbers to the database
    virtual void StoreReleaseNumbers(int relType = -1);

    // return MDBVersion number from database
    virtual int GetVersionNumber();

    //read release numbers from database
    virtual void GetReleaseNumbers();

    // write the version list to the database
    virtual void StoreVersionList(const cowListInt &);

    // read the version list from the database
    virtual cowListInt RetrieveVersionList(void);

    //return the m_DVersionList associated with the database
    virtual cowListInt GetVersionList();

    // special SaveAs which copies objects from an existing db to
    // a new one created with the passed filename
    virtual bool SaveAs(const QString& filename);

    virtual void SaveAsLeftOIDs();
    
    void CopyOneAdoFromADatabase(dbmDDBC* fromDatabase, const dbmOOID& oidToCopy);

    // return the file path associated with the database
    virtual QFileInfo GetDatabasePath() const;

    virtual void SetDatabasePath(const QFileInfo&);

    // transaction-ops
    virtual void BeginTransaction();
    virtual void CommitTransaction();
    virtual void AbortTransaction();


    //Get release numbers from database
    virtual int GetMajorVersion() { return m_MajorVersion;}
    virtual int GetMinorVersion() { return m_MinorVersion;}
    virtual int GetUpdateVersion(){ return m_UpdateVersion;}
    virtual int GetReleaseType()  { return m_ReleaseType;}
    DfmDatabase* GetDb() { return m_Db;} 
    /*todo
    dbmDMapOID2DfmRef& GetCatalogMap() { return m_Catalog;}
    */
    ~dbmDDBC();

//
// Variables.  MUST be declared const since they're public
//

protected:
private:
    friend class dbcPyDBC;
    // explicitly not provided
    dbmDDBC& operator=(const dbmDDBC&);
    dbmDDBC(const dbmDDBC&);

    DfmDatabase* m_Db; // 8, 1
    QFileInfo m_DbName; // 16
    QFileInfo m_OldDbName; // 88 use for saveAs
    cowListInt m_DbVersionList; // 160 History of database version numbers
    int            m_MajorVersion; // 192, 48
    int            m_MinorVersion; // 196, 49
    int            m_UpdateVersion; // 200, 50
    int            m_ReleaseType; // 204, 51
    dbmDListOID   m_LoadedOIDs; // 208
    /*todo
    // map from our oids to dfm handles
    dbmDMapOID2DfmRef m_Catalog;
    dbmDMapOID2DfmRef m_CatalogNotCopied;
    */
};



#endif  // #ifdef dbmDDBC_h
