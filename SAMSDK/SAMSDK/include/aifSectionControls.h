#ifndef aifSectionControls_h
#define aifSectionControls_h

// File Name: aifSectionControls.h
// Description:  Prints section sub-option for controlling various element info

// Begin local includes
#include <akwKeyword.h>
#include <bmeElemCtrlParams.h>

class aifSectionControls: public akwKeyword
{
public:
    aifSectionControls(const bmeElemCtrlParams&, const QString& name, int analProd);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;
    virtual bool IsEmpty() const;

private:
    const QString name;
    int analysisProduct;
    const bmeElemCtrlParams control;
};

#endif /* aifSectionControls_h */
