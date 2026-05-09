/* -*- mode: c++ -*- */
#ifndef itnKProcedure_h
#define itnKProcedure_h

// Includes

// Begin local includes

#include <modCSubProceduresHub.h>

// Class definition

class itnKProcedure : public modCSubProceduresHub
{
public:

    itnKProcedure();
    ~itnKProcedure();

    bool CheckCurrentAssembly();

protected:
    virtual void OptionDataHook(const modCStep&);
    virtual void ValueChangedHook(const modCStep& step);
    virtual int CancelOKHook(int unsavedGuiData, QString& outConfirmationMsg);
};

#endif