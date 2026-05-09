#ifndef romTransporter_h
#define romTransporter_h

#include <time.h>

// Begin local includes
#include <typTypeTag.h>

#include <clsPC.h>
#include <clsClassRegistrar.h>
#include <clsClassMetadata.h>
#include <clsCollectionType.h>

#include <clsIntCOW.h>

#include <rfmDatabase.h>
#include <rfmTable.h>

#include <romTransporterBase.h>
#include <romMapClassID2Handle.h>
#include <romMapClassID2ClassBag.h>

#include <romHistory.h>
#include <romHistoryEntry.h>

#include <romCowBarn.h>
#include <romWriteRecord.h>

#include <romCidOid.h>
#include <romCidPtr.h>
#include <cowMap.h>
#include <QString>
#include <cowMapInt2Int.h>

#include <romWIPInterface.h>
#include <omiBlkBitVect.h>
// End local includes

struct romTransporterBaseCidCow
{
    romTransporterBaseCidCow() : m_BaseCid(typNONE), m_Cow(NULL) {};
    romTransporterBaseCidCow(typTypeTag baseCid, clsIntCOW* cow) : m_BaseCid(baseCid), m_Cow(cow) {};

    typTypeTag m_BaseCid;
    clsIntCOW* m_Cow;
};

class QString;

class rfmFile;
class rfmTable;
class rfmRow;

class clsUid;
class clsPC;

class romMementoWrite;
class romPtrBarn;


typedef rfmTableMetadata* rfmTableMetadataPtr;

COWMAP_ITER_DECL(int, rfmTableMetadata, romMapVersion2TableMD)

typedef romMapVersion2TableMD* romMapVersion2TableMDPtr;

COWMAP_ITER_DECL(typTypeTag, romMapVersion2TableMD, romMapClassID2MapVersion2TableMD)

class romTransporter : public romTransporterBase
{
public:

    // Open an existing database
    romTransporter(const clsClassRegistrar& classMD,
        const QString& file,
        const QString& magic,
        int releaseType = -1);

    // Create a new database with description
    romTransporter(const clsClassRegistrar& classMD,
        const QString& file,
        const QString& magic,
        const QString& description,
        time_t creationTime = 0,
        int releaseType = -1);

    void InitExsisting(int releaseType = -1);
    void InitNew(int releaseType = -1);

    void FillMapClassName2ClassVersion(int classVersion);

    virtual ~romTransporter();

    inline rfmDatabase& Database(void) { return m_Database; };

    inline const QString& DbId(void) const { return m_DbId; };

    void Flush();
    void FlushDatabase();
    void FlushPCs();
    int Snap(void);

    const romClassBag& GetClassBagForWrite(typTypeTag cid);
    const romClassBag& GetClassBagForWrite(typTypeTag cid, int versionNumber);

    const romClassBag& GetClassBagForRead(typTypeTag cid);

    int GetTableSize(typTypeTag cid);

    const clsClassMetadata& GetClassMD(typTypeTag classID) const;
    const clsClassMetadata& GetClassMD(typTypeTag classID, int versionNumber) const;

    const clsClassMetadata& FindMDWithDtor(typTypeTag classID) const;

    inline typTypeTag GetBaseClassID(typTypeTag cid) const
    {
        return m_ClassReg.ConstGet(cid).BaseClassID();
    }

    void CheckInheritence(typTypeTag cid, typTypeTag baseCid);

    void* CheckReadObjPtr(int oid, typTypeTag cid, typTypeTag baseCid);
    const clsIntCOW* CheckReadObjCow(int oid, typTypeTag cid, typTypeTag baseCid);

    romMementoWrite* MakeRefMemento(rfmRow& row, typTypeTag cid, const clsUid& uid);
    romMementoWrite* MakeRefMementoWithPtr(rfmRow& row, typTypeTag cid, const clsUid& uid, const void* objPtr);

    inline romHistory& History(void) { return m_History; };

    inline romCowBarn& CowBarn(void) { return m_CowBarn; };
    romPtrBarn* SetPtrBarn(romPtrBarn* newPtrBarn);
    romPtrBarn* PtrBarnPtr() const { return m_PtrBarn; };

    inline int ReadOnly(void) const { return m_Database.ReadOnly(); };

    romWriteRecord* SetWriteRecord(romWriteRecord* record);
    bool Record(romHistoryEntry* entry) { return m_WriteRecord ? m_WriteRecord->Record(entry) : true; }

    void RegisterPC(clsPC* pc);

    //
    //This method was added for setup information in SchemaInitialize
    // database conversion
    void SetupTableMetadata(const clsClassMetadata& classMD);


    const cowMapInt2Int& GetMapClassID2ParentID() const { return m_MapClassID2ParentID; }

    //
    // Based on a ClassID and version number retrieves the table metadata
    // used in database conversion
    const rfmTableMetadata& GetTableMetadata(const typTypeTag cid, const int version) const;

    int GetNextVersion(const typTypeTag, const int) const;

    int GetPreviousVersion(const typTypeTag, const int) const;
    
    inline romMapClassID2Handle& GetCatalogMap() { return m_CatalogMap; }

    void CheckCollectionType(clsCollectionType colType, typTypeTag classID, const QString& fieldName) const;

    inline int GetMajorVersionNumber() const { return m_MajorVersionNumber; };
    inline int GetMinorVersionNumber() const { return m_MinorVersionNumber; };
    inline int GetUpdateVersionNumber() const { return m_UpdateVersionNumber; };
    inline int GetReleaseType() const { return m_ReleaseType; };

    // Interface for WIP feedback during read/write operations
    void StartWIP() { if (m_Wip != 0) m_Wip->Start(); }
    void EndWIP() { if (m_Wip != 0) m_Wip->End(); }
    void SetWIPInterface(romWIPInterface* wip) { m_Wip = wip; }

private:
    void SetupTable(const clsClassMetadata& classMD);

    void* ReallyReadObjPtr(int oid, typTypeTag cid, const clsUid& uid);

    void InitializeInternalTables(void);

    // Data members
    const clsClassRegistrar& m_ClassReg; // 8, 1
    clsClassRegistrar m_InternalClassReg; // 16, 2

    rfmDatabase m_Database; // 96
    QString m_DbId; // 112, 14; 120, 15 

    romMapClassID2ClassBag       m_ClassBagMap; // 128


    rfmTable                     m_CatalogTable; // 152, 19
    
    romMapClassID2Handle         m_CatalogMap;

    romMapClassID2MapVersion2TableMD m_CatalogMapHistory; // 200

    int                           m_MajorVersionNumber; // 224, 56
    int                           m_MinorVersionNumber; // 228, 57
    int                           m_UpdateVersionNumber; // 232, 58
    int                           m_ReleaseType; // 236, 59

    romHistory                   m_History; // 240

    romCowBarn                   m_CowBarn; // 320

    clsPC                        m_PCListAnchor; // 392

    //maps a ClassID into the existing ParentID
    cowMapInt2Int                m_MapClassID2ParentID; // 416

    romPtrBarn* m_PtrBarn; // 440, 55

    romWriteRecord* m_WriteRecord; // 448, 56

    romWIPInterface* m_Wip; // 456, 57

    // Disabled.
    romTransporter& operator= (const romTransporter&);
    romTransporter(const romTransporter&);
};

#endif