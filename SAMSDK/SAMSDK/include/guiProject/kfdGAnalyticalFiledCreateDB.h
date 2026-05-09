/* -*- mode: c++ -*- */
#ifndef itnGConstraintCreateDB_h
#define itnGConstraintCreateDB_h
//
// Includes
//

// Begin local includes

#include <gfwCreateDB.h>
#include <typTypeTag.h>
#include <QGroupBox>
#include <QListWidget>

//
// Forward declarations
//

class AFXTextField;
class AFXList;
class QString;
class kfdGAnalyticalFiledCreateForm;


//
// Class definition
//

class kfdGAnalyticalFiledCreateDB : public gfwCreateDB
{
    Q_OBJECT

public:

    // Constructor and destructor:
    kfdGAnalyticalFiledCreateDB(kfdGAnalyticalFiledCreateForm*, QObject* nameTgt);
    ~kfdGAnalyticalFiledCreateDB();

    void GetCreateData(QString& name,QString& type);

    // Callbacks
    void CreateTypesList();

public:
    virtual void Populate();

private:
    kfdGAnalyticalFiledCreateDB(const kfdGAnalyticalFiledCreateDB&);
    kfdGAnalyticalFiledCreateDB& operator=(const kfdGAnalyticalFiledCreateDB&);

    void AddToControlArea();

    // Data Members:
private:
    QString type;
    QGroupBox* typeGroupBox; // 440, 55
    QListWidget* fieldTypes; // 448, 56
};

#endif  