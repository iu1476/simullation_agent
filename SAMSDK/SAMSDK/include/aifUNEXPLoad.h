/*   -*- mode: c++ -*-   */
#ifndef aifUNEXPLoad_h
#define aifUNEXPLoad_h

// Begin local includes

#include <akwKeyword.h>
#include <kloCLoad.h>
#include <kloCUNEXPLoad.h>
#include <akwModelInfo.h>

#include <mdlPropAttributeState.h>

// Class definition

class aifUNEXPLoad: public akwKeyword
{
public:
    aifUNEXPLoad(
        const kloCUNEXPLoad&,
        const QString& loadName,
        const QString& stepName,
        bool,
        const akwModelInfo& _mi
    );

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:
    const kloCUNEXPLoad& unexpLoad; // 8, 1
    QString stepName, loadName; // 16, 2; 24, 3; 32, 4; 40, 5
    bool opEqualsMod; // 48
    const akwModelInfo &mInfo; // 56
};

#endif // aifUNEXPLoad_h
