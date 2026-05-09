/* -*- mode: c++ -*- */
#ifndef pyoJournal_h
#define pyoJournal_h

//
// Includes
//

// Begin local includes
#include <QString>
#include <cowListString.h>

#define REPLAY_FILE_NAME "sam.rpy"
#define REPLAY_STATE_FILE_NAME "sam.rpyState"

//
// Forward declarations
//
class aioofstream;
class nexException;
typedef struct _object PyObject;

//
// Class definition
//

///////////////////////////////////////////////////////////////////////
//
// pyoJournal class
//    The journal class is used to jounal python commands.
//    The interesting characteristics of this class are
//     1. lazy opening of the file. The file will not be opened
//        until the first command is journaled.


class pyoJournal
{
public:
    enum openModeEnm { CLOBBER, NOCLOBBER};

    pyoJournal(){};
    virtual ~pyoJournal (){};

    virtual bool JournalMethodCall(const QString&path,
			   const QString &methodName,
			   PyObject *args,    // argument tuple
			   PyObject *kywds) = 0;  // keyword dictionary.
    // Journal a python method call.
    //     path.methodName(arg1..argn,kywd1..kywdn)

    // journal a deletion.
    virtual void JournalDelete(const QString &path, const QString &key) = 0;
    virtual void JournalDelete(const QString &path, int index) = 0;
    virtual void JournalDeleteAttr(const QString &path, const QString &name) = 0;
    virtual void JournalDeletePath(const QString &path) = 0;

    virtual void JournalException(const nexException &,bool includeTrace = true) = 0;
    // Journal an exception as comments in the Journal file.

    virtual void JournalAsComment(const QString &, QString Prefix="# ") = 0;
    // journal string as a comment in the journal file.

    virtual void JournalString(const QString &s) = 0;
    // journal string to the journal file without breaking into lines.
    // (used by typeJournal - abaqus.ptj)

    virtual aioofstream& jStream() = 0;

    // return a reference to the journal stream, and open the file
    // if it is not already open.
    

    virtual void Empty() = 0;
    // Empty the journal file
    //    When emptied, the journal file will be deleted until the
    //    next write to the file.

    virtual void Open(const QString &newname, openModeEnm = NOCLOBBER) = 0;
    // Close the old Journal file and open a new one.
    // The new file will not be created until the next write 
    // to the journal.
    //    Open will write import statements for each module
    //    currently loaded.

    virtual void LogSaveDateAndTime() = 0;
    // put a comment in the journal file giving the date, time, and user
    // who saved to the mdb.

    virtual bool LogHeader() = 0;
    // put a comment at the top of the file listing the user, date, time,
    // and abaqus version id.

    virtual void LogModuleImport(QString moduleName) = 0;
    // record module import into the recover and mdbjournal files
    // if the module is not already imported.
    //

   virtual QString Name() const = 0;

   virtual void Mark() = 0;
   // mark the current location of the file for use with the 
   // following functions 

   virtual void RewindToMark() = 0;
   // move the position of the stream back to the last mark

   virtual void CommentBackToMark() = 0;
   
   virtual void Flush() = 0;
   virtual void ClearError() = 0; 

protected:
    virtual void VersionJournal () = 0;
    // some journal files are versioned

private :
    // copying of this object is not allowed.
    pyoJournal(const pyoJournal &);
    pyoJournal &operator=(const pyoJournal &);

};

#endif  // #ifdef pyoJournal 
