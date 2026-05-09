/*   -*- mode: c++ -*-   */
#ifndef aifInertiaRelief_h
#define aifInertiaRelief_h

// Begin local includes

#include <akwKeyword.h>
#include <kloCLoad.h>
#include <kloCInertiaRelief.h>
#include <akwModelInfo.h>

#include <mdlPropAttributeState.h>

// Class definition

class aifInertiaRelief: public akwKeyword
{
public:
    aifInertiaRelief(
        const kloCInertiaRelief&,
        const QString& loadName,
        const QString& stepName,
        bool,
        const akwModelInfo& _mi
    );

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:
    bool CheckDeactivate(const mdlPropagationStatusEnm & );
    bool WriteInertiaReliefCard(QTextStream&) const;
    void WriteInertiaReliefData(QTextStream&) const;
    bool WriteFreeDir(QTextStream&, int dir, const kloCInertiaReliefState&) const;


    const kloCInertiaRelief& inertiaRelief; // 8, 1
    QString stepName, loadName; // 16, 2; 24, 3; 32, 4; 40, 5
    bool opEqualsMod; // 48
    bool deactivate; // 49
    const akwModelInfo &mInfo; // 56
};

#endif // aifInertiaRelief_h
