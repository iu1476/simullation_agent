/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: pxyKPytModule.h
// 

#ifndef pxyKPytModule_h
#define pxyKPytModule_h

// begin local includes

#include <pyoModule.h>

//
// Class definition
//
#include<odbEnum.h>
#include <utfResEnum.h>
#include <odaOdbIntObj.h>
#include <odpCSymConst.h>

class pxyKPytModule : public pyoModule
{
public:
    pxyKPytModule();
    ~pxyKPytModule();

    virtual void DefineConstants();

    void RegisterMathFunctions();

    omuPrimitive* tmpXYDataFromKeyboard(omuArguments&);
    omuPrimitive* tmpXYDataFromFile(omuArguments&);
    omuPrimitive* tmpXYDataFromHistory(omuArguments&);
    omuPrimitive* tmpXYDataFromPath(omuArguments&);
    omuPrimitive* tmpXYDataFromThickness(omuArguments&);
    omuPrimitive* tmpXYDataFromField(omuArguments&);

    omuPrimitive* textStyle(omuArguments&);
    omuPrimitive* lineStyle(omuArguments&);
    omuPrimitive* areaStyle(omuArguments&);
    omuPrimitive* symbolStyle(omuArguments&);
    omuPrimitive* quantityType(omuArguments&);

private:
    /////////////////
    // Hidden
    pxyKPytModule(const pxyKPytModule&);
    pxyKPytModule& operator=(const pxyKPytModule&);

    omuPrimTuple pxyKPytModule::GetXYList(
        const QString& stepName,
        const QString& key,
        const QString& refineLabel,
        const odbOdb& odb,
        const odbResultPositionConst& outputPosition,
        omuPrimTuple& labels);


};

#endif  // #ifdef pxyKPytModule_h
