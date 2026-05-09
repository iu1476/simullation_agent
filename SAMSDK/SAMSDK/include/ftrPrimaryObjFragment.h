/* -*- mode: c++ -*- */
#ifndef ftrPrimaryObjFragment_h
#define ftrPrimaryObjFragment_h


//
// Begin Local Includes
//
#include <QString>
#include <omuFragment.h>
#include <ftrPrimaryObjShortcut.h>
/* todo
#include <ftr_CmdClient.h>
*/
#include <ftrPrimaryIntObj.h>

class basNewModel;

//
// Class definition
//

class ftrPrimaryObjFragment : public omuFragment<ftrPrimaryIntObj>
{
public:
    ftrPrimaryObjFragment() : _primaryObject(0), _model(0) {}

    virtual ~ftrPrimaryObjFragment();


    omuPrimitive* Copy() const;

    // fragment primary obj state
    void SetModelName(const QString& _name) { modelName = _name; }

    void SetShortcut(const ftrPrimaryObjShortcut& _sc) { poShortcut = _sc; }

    QString ModelName() const { return modelName; }
    ftrPrimaryObjShortcut PoShortcut() const { return poShortcut; }
    const omuShortcut& BaseShortcut() const { return poShortcut; }
    ftrPrimaryObject* PrimaryObject() const { return _primaryObject; }
    basNewModel* Model() const { return _model; }

    virtual omuPrimitive* CallMethod(
        const char* path,
        const char* methodName,
        omuArguments& args
    )const;

private:
    QString modelName;
    ftrPrimaryObjShortcut poShortcut;
    mutable ftrPrimaryObject* _primaryObject;
    mutable basNewModel* _model;
};

#endif  // #ifdef ftr_PrimaryObjFragment_h
