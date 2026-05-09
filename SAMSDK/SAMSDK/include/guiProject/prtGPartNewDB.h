/* -*- mode: c++ -*- */
#ifndef prtGPartNewDB_h
#define prtGPartNewDB_h

// Includes
// Begin Local Includes
#include <gfwCreateDB.h>
#include <cowListInt.h>

//
// Forward declarations
class prtGPartNewForm;

// Class definition

class prtGPartNewDB : public gfwCreateDB
{
    Q_OBJECT
public:
    // Constructor and destructor:
    prtGPartNewDB(prtGPartNewForm*, const QString& title, QObject* nameTgt);
    ~prtGPartNewDB();
private:
    // Copy constructor and operators with no definitions:
    prtGPartNewDB(const prtGPartNewDB&);
    prtGPartNewDB& operator=(const prtGPartNewDB&);
    int operator==(const prtGPartNewDB&) const;
    int operator!=(const prtGPartNewDB&) const;
public slots:
    void onCmdOk(int);
private:
    prtGPartNewForm* form;
};

#endif  // #ifdef prtGPartNewDB_h