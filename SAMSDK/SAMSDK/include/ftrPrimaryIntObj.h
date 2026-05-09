/* -*- mode: c++ -*- */
#ifndef ftrPrimaryIntObj_h
#define ftrPrimaryIntObj_h

//
// Begin Local Includes
//
#include <QString>
#include <omuExtendableIntObj.h>
#include <ftrPrimaryObjShortcut.h>

//
// Forward Declarations
//
class ftrCmdClient;
class basMdb;
class ftrPrimaryObject;


//
// Class definition
//

class ftrPrimaryIntObj : public omuExtendableIntObj<ftrPrimaryIntObj>
{
    friend class omuExtendableIntObj<ftrPrimaryIntObj>;
public:
    // Constructors, Destructor

    ftrPrimaryIntObj(const  ftrPrimaryObjShortcut& poSC, const QString& model);
    ~ftrPrimaryIntObj();

    virtual omuPrimitive* CallMethod(const char* path, const char* methodName, omuArguments& args) const;

    // allow fragments to modify command path for queries
    virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;

    virtual omuPrimitive* GetMember(const char* memName)const;
    virtual omuPrimitive* Copy() const;

    omuPrimitive* Name();
    omuPrimitive* GetTimeStamp();

    ftrPrimaryObjShortcut PoShortcut() const { return poShortcut; }
    const omuShortcut& BaseShortcut() const { return poShortcut; }
    ftrPrimaryObject* PrimaryObject() { return _primaryObject; }

protected:

    QString modelName;
    ftrPrimaryObjShortcut poShortcut;

    // following to be used by  methods - they are temporarily created
    // just before a method is called
    ftrPrimaryObject* _primaryObject;
    basNewModel* _model;
};

#endif  // #ifdef ftr_PrimaryIntObj_h