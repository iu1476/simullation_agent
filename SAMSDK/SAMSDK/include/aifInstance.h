/*   -*- mode: c++ -*-   */
#ifndef aifInstance_h
#define aifInstance_h

// Begin local includes
#include <akwKeyword.h>
#include <gslMatrix.h>
//#include <kpfCInitialState.h>  //TO DO
#include <akwModel.h>

// Forward declarations
class asoFPartInstance;

class aifInstance: public akwKeyword
{
public:
   /* aifInstance(const akwModel &m,const asoF_PartInstance* pi,
                 const bool initState, const kpfCInitialState &is);*/
    aifInstance(const akwModel &m,const asoFPartInstance* pi);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:
    // extracts and stores the initial state related data
    void FindInitialState(const akwModel& model,const QString& instName);

    const QString name;
    const QString partName;
    const gslMatrix transform;
    bool hasInitialState;
    /*kpfCFieldCOW initialStateField;
    kpfCFieldStateCOW initialStateFieldState;*/
    akwModelCOW model;
};

#endif /* aifInstance_h */
