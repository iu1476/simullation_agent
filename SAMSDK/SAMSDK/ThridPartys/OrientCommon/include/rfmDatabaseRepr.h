#ifndef rfmDatabaseRepr_h
#define rfmDatabaseRepr_h

#include <QString>

#include <rfmFileStatus.h>
#include <rfmType.h>
#include <rfmHandle.h>
#include <rfmDBMetadata.h>

class rfmStringManager;
class rfmTableRepr;
class rfmSpaceRepr;
class rfmArrayRepr;

class rfmDatabaseRepr
{
public:
	rfmDatabaseRepr();
	virtual ~rfmDatabaseRepr();

public:
    virtual const QString& FileName() const = 0;
    virtual QString Description() const = 0;
    virtual bool ReadOnly() const = 0;
    virtual void Flush() = 0;
    virtual int Snap() = 0;
    virtual int GetFlushCount() const = 0;
    virtual void SetCreationTime(time_t creationTime) = 0;

    virtual rfmHandle RootTableHandle() const = 0;
    virtual rfmHandle RootTableHandle2() const = 0;

    virtual void* RootId() const = 0;

    /*todo
    virtual rfmFileStatus FileStatus() const = 0;
    virtual QString CheckNODBCache() = 0;

    virtual void ReaderSemaphoreSet() = 0;
    virtual void ReaderSemaphoreClear() = 0;
    */

    rfmType HandleType(const rfmHandle& handle);

    /*todo
    virtual cowListString GetObjStatistics(const rfmHandle& handle) const = 0;
    virtual cowListString GetDBStatistics(void) const = 0;
    virtual QString GetObjectLocationReport(const size_t& place) const = 0;
    */

    const rfmTableMetadata& Bind(const rfmTableMetadata& sourceTableMD);
    void Bind(void);

    bool HasTable(const QString& name) const;

    const size_t& GetTableMetadataHandle(const QString& name) const;
    const rfmTableMetadata& GetTableMetadata(const size_t& handle) const;
    const rfmTableMetadata& GetTableMetadata(const QString& name) const;
    cowListString GetTableMetadataNames() const;

    void InsertInMapClassName2ClassVersion(const QString& className, const int classVersion);
    const cowMapString2Int& GetMapClassName2ClassVersion() const;

    virtual rfmStringManager& StringManager() = 0;

    virtual rfmSpaceRepr* Space(int extentQuantum = -1) = 0;
    virtual rfmSpaceRepr* Space(const rfmHandle& handle, int extentQuantum = -1) = 0;

    // create
    rfmArrayRepr* Array(rfmType type, int fieldCount, int extentQuantum = -1, int bsz = 0);
    rfmArrayRepr* Array(rfmType type, rfmHandle handle, int extentQuantum = -1, int bsz = 0);
    // open

    rfmTableRepr* Table(const QString& name,
        int extentQuantum = -1,
        int threshold = -1);
    /*todo
    rfmTable Table(const rfmTableMetadata& md,
        int extentQuantum = -1,
        int threshold = -1);
    */
    rfmTableRepr* Table(rfmHandle handle,
        int extentQuantum = -1,
        int threshold = -1);

    virtual int NextHandle() = 0;

protected:
    rfmDBMetadataTP m_DBMetadata; // 8, 1

};

#endif