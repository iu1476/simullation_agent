/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
#ifndef pyoCmdsJournal_h
#define pyoCmdsJournal_h

//
// Includes
//

//
// Begin Local Includes
//
#include <omiSingleton.h>
#include <Python.h>
#include <QString>

//
// Forward Declarations
//
class pyoJournal;

typedef void (*qryEvalCB)();


//
// Class definition
//

class pyoCmdsJournal : public omiSingleton<pyoCmdsJournal>
{
    friend class omiSingleton<pyoCmdsJournal>;

    // Private Constructor
    pyoCmdsJournal();

public:
    // Destructor
    ~pyoCmdsJournal();

    bool JournallingOn() const;

    void JournalDelete(const QString& path, const QString& key);
    void JournalDelete(const QString& path, int index);

    bool JournalMethodCall(const QString& path,
        const QString& methodName,
        PyObject* args,    // argument tuple
        PyObject* kywds,   // keyword dictionary.
        PyObject* pyCaller); // calling object

    void LogModuleImport(QString moduleName);

    void AddJournal(pyoJournal*);
    void DeleteJournal();

    // Add mechanism so queries can be evaluated immediately when deleting from a dictionary
    // done this way (as a blind callback) to avoid a direct dependancy on qryK
    // The command delivery role which depends on both pyo and qryK sets the callback
    void setQryEvalCB(qryEvalCB func)
    {
        evalQry = func;
    }

    void evaluateQueries() { (*evalQry)(); }

    bool inExecFile;
    QString getExecFileCmd() const { return execFileCmd; }
    QString getExecFileDir() const { return execFileDir; }
    void SetExecFileCmd(QString cmd);

protected:
    pyoJournal* journal;

private:
    qryEvalCB evalQry;
    QString execFileCmd;
    QString execFileDir; // includes trailing slash
};

#endif  // #ifdef pyo_CmdsJournal_h