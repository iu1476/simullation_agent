#ifndef rfmDatabaseReprFile_h
#define rfmDatabaseReprFile_h

#include <rfmDatabaseRepr.h>
#include <rfmStringManagerFile.h>
//
struct __db;
typedef __db DB;


class rfmDatabaseReprFile : public rfmDatabaseRepr
{
    friend class rfmDatabase;

public:
    rfmDatabaseReprFile();
	virtual ~rfmDatabaseReprFile();

public:
    virtual const QString& FileName() const;
    virtual QString Description() const;
    virtual bool ReadOnly() const;
    virtual void Flush();
    virtual int Snap();
    virtual int GetFlushCount() const;
    virtual void SetCreationTime(time_t creationTime);

    virtual rfmHandle RootTableHandle() const;
    virtual rfmHandle RootTableHandle2() const;

    virtual void* RootId() const;

    /*todo
    virtual rfmFileStatus FileStatus() const;
    virtual QString CheckNODBCache();

    virtual void ReaderSemaphoreSet();
    virtual void ReaderSemaphoreClear();

    virtual cowListString GetObjStatistics(const rfmHandle& handle) const;
    virtual cowListString GetDBStatistics(void) const;
    virtual QString GetObjectLocationReport(const size_t& place) const;
    */
    virtual rfmStringManager& StringManager();

    virtual rfmSpaceRepr* Space(int extentQuantum = -1);
    virtual rfmSpaceRepr* Space(const rfmHandle& handle, int extentQuantum = -1);

public:
    void Open(const QString& file, const QString& magic);
    void Create(const QString& file, const QString& magic, const QString& description, time_t creationTime);

public:
    virtual int NextHandle();
private:
    DB* m_DbPtr;
    QString m_FilePath;
    QString m_Magic;
    bool dirty;
    rfmStringManagerFile m_StringManagerFile;
    int m_NextHandle;
};

#endif