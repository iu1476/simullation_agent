/* -*- mode: c++ -*- */
#ifndef mmgKButtonMethodImpl_h
#define mmgKButtonMethodImpl_h


// Begin Local Includes

#include <modCButtonMethodImpl.h>

// Forward Declarations

class mdmCMouseInfo;
class modCStepStateInfo;
class modCStrategy;


// Class definition

class mmgKButtonMethodImpl : public modCButtonMethodImpl
{
public:
    mmgKButtonMethodImpl(
        const cowListString& regNameList,
        const cowListString& mb3NameList,
        const cowListString& aliases,
        modCStrategy* strategy,
        const QString& methodName,
        int defChoice = 1,
        bool onlyValueChanged = false
    );
    mmgKButtonMethodImpl(
        const cowListString& regNameList,
        const cowListString& mb3NameList,
        const cowListString& aliases,
        modCStrategy* strategy,
        const QString& methodName,
        const QString& prompt,
        int defChoice = 1,
        bool onlyValueChanged = false
    );
    ~mmgKButtonMethodImpl();

    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    // External interface to the method implementation.
    virtual void ExternalDone(const modCStepStateInfo*);
    virtual void ExternalValueChanged(const modCStepStateInfo*);
    virtual void ExternalDirectManipulation(const mdmCMouseInfo*);

protected:

    modCStrategy* m_strategy; // 128, 16
    QString m_methodName; // 136, 17; 144, 18
    QString m_prompt; // 152, 19; 160, 20
    int m_defChoice; // 168, 42
    bool m_onlyValueChanged; // 172
};

#endif  // #ifdef mmgKButtonMethodImpl_h