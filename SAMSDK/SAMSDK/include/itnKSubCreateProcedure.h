/* -*- mode: c++ -*- */
#ifndef itnKSubCreateProcedureh
#define itnKSubCreateProcedureh

///////////////////////////////////////////////////////////////////////////////
//
// File Name: itnKSubCreateProcedure.h
// 

// Includes

// Forward Declarations

class itnKInteractionCreateProc;

// Begin local includes

#include <QString>
#include <itnKSubProcedure.h>
#include <rgnCTypes.h>

// Class definition

class itnKSubCreateProcedure : public itnKSubProcedure
{
public:

    itnKSubCreateProcedure(
        itnKProcedure* proc,
        const QString& objName,
        const QString& stpName,
        bool singlePoint = false
    );

    ~itnKSubCreateProcedure();

protected:

    bool CheckCurrentAssembly();
};


#endif