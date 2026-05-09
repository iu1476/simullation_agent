#ifndef rfmFile_h
#define rfmFile_h

// begin local includes
#include <cowCountedHld.h>
#include <utlFileAccess.h>
// end local includes

class rfmFileRepr;
COWCOUNTEDHLD_DECL(rfmFileRepr, rfmFileReprPtr);

class QString;

class rfmFile
{
public:
    inline rfmFile() {};

    // Accepts URL if access is read-only
    static rfmFile Open(const QString& fileName,
        utlFileAccess access_type = ReadAccess,
        bool extendAllowed = true);

    // This opens either a URL or a file for read.  Password ignored for file.
    static rfmFile Open(const QString& fileName, const QString passWord);

    static rfmFile CreateCompressed(const QString& fileName);

    const QString& FileName() const;
    bool ReadOnly() const;

    void Copy(rfmFile const&); // Don't count on this being very efficient.

    rfmFileRepr* Repr() { return m_Repr.GetPtr(); };
    const rfmFileRepr* ConstRepr() const { return &m_Repr.GetRef(); };

private:
    friend class rfmDatabaseReprFile;
    friend class rfmSpaceReprFile;

    rfmFile(rfmFileRepr* repr);

    rfmFileReprPtr m_Repr;
};

#endif