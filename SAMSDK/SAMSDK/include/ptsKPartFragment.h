/* -*- mode: c++ -*- */
#ifndef ptsKPartFragment_h
#define ptsKPartFragment_h


//
// Begin Local Includes
//
#include <QString>
#include <omuFragment.h>
#include <ptsKPartIntObj.h>
class ptsKPartIntObj;
class omuArguments;
class basNewModel;


//
// Class definition
//

class ptsKPartFragment : public omuFragment<ptsKPartIntObj>
{
public:
    ptsKPartFragment();

    virtual ~ptsKPartFragment();


    omuPrimitive* Copy() const;

    void SetShortcut(const ftrPrimaryObjShortcut& sc) { poShortcut = sc; }
    ftrPrimaryObjShortcut PartShortcut() const { return poShortcut; }
    const omuShortcut& BaseShortcut() { return poShortcut; }

    // the following can be called only from Methods, not Members
    ptoKPart* GetPart() { return m_part; }
    const ptoKPart* ConstGetPart()const { return m_part; }

    omuPrimitive* CallMethod(const char* path, const char* methodName, omuArguments& args)const;

protected:
    basNewModel* Model() const { return model; }

private:
    ftrPrimaryObjShortcut poShortcut;
    ptoKPart* m_part;
    basNewModel* model;
};

#endif  // #ifdef ptsKPartFragment_h