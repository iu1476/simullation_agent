/* -*- mode: c++ -*- */
#ifndef brpAcisIntObj_h
#define brpAcisIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <brpImportHolder.h>
#include <omuArguments.h>

//
// Forward declarations
//
class brpImportHolder;

//
// Class definition
//

class brpAcisIntObj : public omuInterfaceObj
{
public:

    // Constructors, Destructor
    brpAcisIntObj(QString& fileType);

    brpAcisIntObj(QString& fileType, const omuArguments& opt);

    ~brpAcisIntObj();

    static const char* TypeName();    // used for dynamic typing.

    virtual QString FullRepr() const;

    // Get acis object
    brpImportHolder& GetImportObject() const;

    // Print acis object
    omuPrimitive* Write(omuArguments& args) const;

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    omuPrimitive* NumberOfParts();

    void SetOptionalArgs(const omuArguments& args);
private:

    QString _fileType; // sat, igs. vda
    omuArguments opt_args; // 600

};

#endif  // #ifdef brpAcisIntObj_h