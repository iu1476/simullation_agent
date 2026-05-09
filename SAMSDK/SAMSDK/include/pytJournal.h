/* -*- mode: c++ -*- */
#ifndef pytJournal_h
#define pytJournal_h

//
// Includes
//

// Begin local includes
#include <pyoJournal.h>

// End local includes
// Forward declarations
class nexException;
class pytPrettyPrint;
class aioofstream;
typedef struct _object PyObject;

//
// Class definition
//

///////////////////////////////////////////////////////////////////////
//
// pytJournal class
//    The journal class is used to jounal python commands.
//    The interesting characteristics of this class are
//     1. lazy opening of the file. The file will not be opened
//        until the first command is journaled.


class pytJournal : public pyoJournal
{
public:

    pytJournal(const QString filename, pyoJournal::openModeEnm = pyoJournal::NOCLOBBER);
    ~pytJournal();

    virtual bool JournalMethodCall(const QString& path,
        const QString& methodName,
        PyObject* args,    // argument tuple
        PyObject* kywds);  // keyword dictionary.
// Journal a python method call.
//     path.methodName(arg1..argn,kywd1..kywdn)

    virtual void JournalDelete(const QString& path, const QString& key);
    virtual void JournalDelete(const QString& path, int index);
    virtual void JournalDeleteAttr(const QString& path, const QString& name);
    virtual void JournalDeletePath(const QString& path);


    // journal a deletion.

    virtual  void JournalException(const nexException&, bool includeTrace = true);
    // Journal an exception as comments in the Journal file.

    virtual void JournalAsComment(const QString&, QString Prefix = "# ");
    // journal string as a comment in the journal file.

    virtual void JournalString(const QString&);
    // journal string to the journal file without breaking into lines.
    // (used by typeJournal - abaqus.ptj)

    virtual aioofstream& jStream() {
        LazyOpenFile();
        return *journalStream;
    }
    // return a reference to the journal stream, and open the file
    // if it is not already open.


    virtual void Empty();
    // Empty the journal file
    //    When emptied, the journal file will be deleted until the
    //    next write to the file.

    virtual void Open(const QString& newname, pyoJournal::openModeEnm = pyoJournal::NOCLOBBER);
    // Close the old Journal file and open a new one.
    // The new file will not be created until the next write 
    // to the journal.
    //    Open will write import statements for each module
    //    currently loaded.

    void Concat(pytJournal&);
    // Concatenate a journal file to the end of this journal file.

    virtual void LogSaveDateAndTime();
    // put a comment in the journal file giving the date, time, and user
    // who saved to the mdb.

    virtual bool LogHeader();
    // put a comment at the top of the file listing the user, date, time,
    // and abaqus version id.

    virtual void LogModuleImport(QString moduleName);
    // record module import into the recover and mdbjournal files
    // if the module is not already imported.
    //

    virtual QString Name() const { return journalName; }

    virtual void Mark();
    // mark the current location of the file for use with the 
    // following functions 

    virtual void RewindToMark();
    // move the position of the stream back to the last mark

    virtual void CommentBackToMark();
    // comment out the lines in the file back to the last mark

    virtual void Flush();

    void ClearError();

protected:
    virtual void VersionJournal();
    // some journal files are versioned

private:
    // Journal a python argument list
    void JournalArglist(pytPrettyPrint&, PyObject* args, PyObject* kywds);

    void JournalPythonArgument(pytPrettyPrint&, PyObject* item, bool addCloseParen = false);

    void LazyOpenFile();

    // This routine should be called before any use of the journal file
    // if the journal file is not opened it will be opened by this 
    // routine.

    void Close();
    // helper method for closing the journal file.

    void JournalImportModule(QString moduleName);
    // write import module to the journal file.


    //  Utility function to check if filename == abaqus*.rec
    bool isRecoverName(QString fn);

    aioofstream* journalStream; // 8, 1
    QString journalName; //  16, 2; 24, 3
    openModeEnm openMode; // 32, 8
    bool failedToOpen; // 36, 36
    int openErrno; // 40, 10
    QString openErrMsg; // 48, 6; 56, 7
    cowListString moduleSet;  // 64, module currently loaded.
    QString userName; // 96, 12; 104, 13
    qint64 mark; // 112, 14
    bool m_streamValid; // 120, 120
    const int m_saneMax; // 124, 31
    const int m_defaultBacklog; // 128, 32
    bool m_notifyUser; // 132, 132

    // copying of this object is not allowed.
    pytJournal(const pytJournal&);
    pytJournal& operator=(const pytJournal&);

};

#endif  // #ifdef pytJournal 
