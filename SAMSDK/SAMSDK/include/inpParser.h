/*   -*- mode: c++ -*-   */
#ifndef inpParser_h
#define inpParser_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: inpParser.h
//
// Description:  
//

// Includes

// Forward declarations

// Begin local includes


#include <inpKeyword.h>
#include <cowListString.h>
#include <aioIFStream.h>

// Constants

const int PARSER_BUFFER = 257;

// Class definition

class inpParser
{
public:

    inpParser(QString inputFileName,
        QString inputDirectory,
        cowListString nests = cowListString(),
        QString password = QString(),
        bool testcheckout = true,
        bool processBulkData = true);
    ~inpParser();

    inpKeywordList Parse(bool exceptions = true);

    const cowListString& GetErrors()   const { return m_errors; }
    const cowListString& GetWarnings()   const { return m_warnings; }
    const cowListString& GetFatalErrors()   const { return m_fatalErrors; }
    const cowListString& GetIncludedFiles() const { return m_includedFiles; }
    const cowListString& GetMissingIncludeFiles() const { return m_missingIncludeFiles; }

private:

    const char* Readline();
    void Buffer(const char*);
    void BufferCommentLine(const char* data);
    void SkipToNextKeyword(bool saveLines = false);
    inpKeyword ParseKeyword(bool exceptions);
    void ParseParameters(inpKeyword&, const QString&, bool exceptions);
    bool IsComment(const char* data) const;
    bool IsKeyword(const char* data) const;
    bool IsEndOfFile() const { return m_endOfFile; }
    cowListString Split(const QString&) const;
    int LineNumber() const { return m_lineNumber; }
    QString FileName() const { return m_fileName; }
    inpKeywordList IncludeFile(const inpKeyword& includeKeyword, bool exceptions);
    QString AppendContinuationLines(const char* data, bool exceptions);
    cowListString SkippedDataLines() const { return m_skippedLines; }
    void Decrypt(char* line);
    void checkRestrictions(const QString& line);

    void saveError(const QString&);
    void saveFatalError(const QString&);


    aioifstream m_input;
    int m_lineNumber;
    QString m_fileName;
    QString m_indir;
    bool m_buffered; // Whether or not a buffered line is being held
    bool m_endOfFile;
    char m_buffer[PARSER_BUFFER];
    QString m_password;
    bool m_encrypted;
    bool m_encryptedHeader;
    bool m_testcheckout;
    bool m_processBulkData;
    double m_decryptionTime;
    inpKeywordList m_keywords;
    cowListString m_nestedFiles;  // List of nested include files
    cowListString m_skippedLines; // Data lines skipped at file top
    cowListString m_includedFiles; // List of included files
    cowListString m_missingIncludeFiles; // List of missing included files
    cowListString m_bufferedComments; // Comment lines (accumulated while terminating the parsing of the previous keyword)
    bool m_hasBufferedComments; // Avoid call .Clear if m_ongoingComments is empty

    // error reporting
    bool m_exceptions;                     // supress non-fatal exceptions
    static const int m_THRESHOLD_ERRORS;   // max number of errors stored
    cowListString m_errors;
    cowListString m_warnings;
    cowListString m_fatalErrors;
};

#endif