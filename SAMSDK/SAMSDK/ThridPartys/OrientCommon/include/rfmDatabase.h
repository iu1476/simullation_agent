#ifndef rfmDatabase_h
#define rfmDatabase_h

#include <time.h>

// begin local includes
#include <QString>
#include <cowCountedHld.h>
#include <cowMapString2Int.h>
#include <cowListString.h>

#include <rfmType.h>
#include <rfmHandle.h>
/* todo
#include <rfmFile.h>
*/
#include <rfmFileStatus.h>
#include <rfmSpace.h>
#include <rfmArrayDouble.h>
#include <rfmArrayFloat.h>
#include <rfmArrayInt.h>
#include <rfmArrayString.h>
#include <rfmTable.h>
/*todo
#include <rfmTaggedStream.h>
*/
// end local includes

class rfmTableMetadata;
class rfmDBMetadata;

class rfmDatabaseRepr;
COWCOUNTEDHLD_DECL(rfmDatabaseRepr, rfmDatabaseReprPtr);

#undef TABLE_MAGIC_NUMBER
#undef STREAM_MAGIC_NUMBER
#undef ARRAY_MAGIC_NUMBER
#undef METADATA_MAGIC_NUMBER
#undef CATALOG_MAGIC_NUMBER
#undef STRING_MAGIC_NUMBER
#undef VERSION_MAGIC_NUMBER

class rfmDatabase
{
public:
    enum {
        TABLE_MAGIC_NUMBER = 0xAAAFBBBE,
        STREAM_MAGIC_NUMBER = 0xFAAFEBBE,
        ARRAY_MAGIC_NUMBER = 0xFFFAEEEB,
        METADATA_MAGIC_NUMBER = 0xFAAAEBBB,
        CATALOG_MAGIC_NUMBER = 0xAFFFBEEE,
        STRING_MAGIC_NUMBER = 0xAAFFBBEE,
        VERSION_MAGIC_NUMBER = 0xFFAAEEBB
    };

    rfmDatabase(rfmDatabaseRepr* repr);

    const QString& FileName() const;

    QString Description() const;

    bool ReadOnly(void) const;

    void Flush(void);
    int Snap(void);
    int GetFlushCount(void) const;

    rfmHandle RootTableHandle(void) const;
    rfmHandle RootTableHandle2(void) const;
    
    const rfmTableMetadata& Bind(const rfmTableMetadata& sourceTableMD);
    void Bind(void);

    bool HasTable(const QString& name) const;

    rfmType HandleType(const rfmHandle& handle);
    /*todo
    cowListString GetObjStatistics(const rfmHandle& handle) const;
    cowListString GetDBStatistics(void) const;
    QString GetObjectLocationReport(size_t const& place) const;
    */
    void SetCreationTime(time_t creationTime);

    rfmFileStatus::RfmFileStatus FileStatus();
    /*todo
    QString CheckNODBCache();

    void ReaderSemaphoreSet();
    void ReaderSemaphoreClear();
    */
    const size_t& GetTableMetadataHandle(const QString& name) const;
    const rfmTableMetadata& GetTableMetadata(const size_t& handle) const;
    const rfmTableMetadata& GetTableMetadata(const QString& name) const;
    cowListString GetTableMetadataNames() const;

    void InsertInMapClassName2ClassVersion(const QString& className, const int classVersion);
    const cowMapString2Int& GetMapClassName2ClassVersion() const;

    rfmSpace Space(int extentQuantum = -1);
    rfmSpace Space(const rfmHandle& handle, int extentQuantum = -1);


    rfmTable Table(const QString& name,
        int extentQuantum = -1,
        int threshold = -1);
    /*todo
    rfmTable Table(const rfmTableMetadata& md,
        int extentQuantum = -1,
        int threshold = -1);
    */
    rfmTable Table(rfmHandle handle,
        int extentQuantum = -1,
        int threshold = -1);

    rfmArrayDouble ArrayDouble(int fieldCount, int extentQuantum = -1, int bsz = 0);
    rfmArrayDouble ArrayDouble(rfmHandle handle, int extentQuantum = -1, int bsz = 0);

    rfmArrayFloat ArrayFloat(int fieldCount, int extentQuantum = -1, int bsz = 0);
    rfmArrayFloat ArrayFloat(rfmHandle handle, int extentQuantum = -1, int bsz = 0);

    rfmArrayInt ArrayInt(int fieldCount, int extentQuantum = -1, int bsz = 0);
    rfmArrayInt ArrayInt(rfmHandle handle, int extentQuantum = -1, int bsz = 0);

    rfmArrayString ArrayString(int fieldCount, int extentQuantum = -1, int bsz = 0);
    rfmArrayString ArrayString(rfmHandle handle, int extentQuantum = -1, int bsz = 0);
    

    /*todo
    rfmTaggedStream TaggedStream(int bufsiz = 0);
    rfmTaggedStream TaggedStream(rfmHandle handle, int bufsiz = 0);
    */
    rfmDatabaseRepr* Repr() { return m_Repr.GetPtr(); };
    const rfmDatabaseRepr* ConstRepr() { return &m_Repr.GetRef(); };
    /* todo
    static bool IsMagic(const rfmFile& file, const QString& magic);
    static time_t GetCreationTime(const rfmFile& file);
    */
    static rfmDatabase Open(const QString& file, const QString& magic);

    static rfmDatabase Create(const QString& file,
        const QString& magic,
        const QString& description,
        time_t creationTime = 0);

private:
    rfmDatabaseReprPtr m_Repr;
};

#endif
