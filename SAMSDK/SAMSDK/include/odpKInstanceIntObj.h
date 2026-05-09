/* -*- mode: c++ -*- */
#ifndef odpKInstanceIntObj_h
#define odpKInstanceIntObj_h
//
// Begin Local Includes
//
#include <QString>
#include <omuInterfaceObj.h>

//
// SECTION: Forward Declarations
//
class odmModel;

//
// SECTION: Class definition
//
class odpKInstanceIntObj: public omuInterfaceObj
{
public:
    // used by session interface object
    odpKInstanceIntObj(const omuShortcut&,
                        odmModel *,
                        const QString &);
    odpKInstanceIntObj(const odpKInstanceIntObj& copy);
    ~odpKInstanceIntObj();

    // used for dynamic typing.
    static const char *TypeName();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const;

    // Members on object
    omuPrimitive* GetName() const;

private:
    QString  m_instanceName;
    odmModel  *m_model;
};

#endif //#ifndef odpKInstanceIntObj
