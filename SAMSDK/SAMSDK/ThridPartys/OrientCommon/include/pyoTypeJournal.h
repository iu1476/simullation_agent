#ifndef pyoTypeJournal_h
#define pyoTypeJournal_h

//
// Includes
//

//
// Begin Local Includes
//
#include <omiSingleton.h>
#include <Python.h>
#include <QString>
#include <QStringList>

//
// Forward Declarations
//
class pyoJournal;

//
// Class definition
//

class pyoTypeJournal : public omiSingleton<pyoTypeJournal>
{
    friend class omiSingleton<pyoTypeJournal>;
  
    // Private Constructor
    pyoTypeJournal();

public:
    // Destructor
    ~pyoTypeJournal();

    void JournalDelete(const QString &path, const QString &key);
    void JournalDelete(const QString &path, int index);
    void JournalDeleteAttr(const QString &path, const QString &name);
    void JournalDeletePath(const QString &path);

    // Write optional type information to journal file
    void WriteTypesToJournal(QString, QString,
                             QString, QString,
                             PyObject*, PyObject*);
  
    // Get string representation of argument list, and argument types
    static void GetArgLists(PyObject*, PyObject*,
                            QString&, QString&);
  
    static QString ArglistTypesWithPrefix(PyObject*, PyObject*,
                                             bool getTypes=false);

    static QString ArglistAsString(PyObject*, PyObject*,
                                      bool getTypes=false);

    static QString GetObjectTypeName(PyObject*);
    static QStringList GetObjectBaseTypeNames(PyObject*);

    // Is type journalling switched on
    bool JournallingOn() const;

    // Add/Delete the journal object to/from this object
    void AddJournal(pyoJournal*);
    void DeleteJournal();

protected:
    pyoJournal *journal;
    bool journalStarted;
};

#endif  // #ifdef pyo_TypeJournal_h
