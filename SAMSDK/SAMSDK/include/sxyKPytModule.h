/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: sxyKPytModule.h
// 

#ifndef sxyKPytModule_h
#define sxyKPytModule_h

// begin local includes

#include <odaOdbIntObj.h>

//
// Class definition
//
#include<odbEnum.h>
#include <utfResEnum.h>
#include <odaOdbIntObj.h>
#include <odpCSymConst.h>
#include <omuPrimTuple.h>

class sxyKPytModule : public odaOdbIntObj
{
public:
    sxyKPytModule(odbOdb& odb);
    ~sxyKPytModule();

    virtual void DefineConstants();

    void RegisterMathFunctions();

    omuPrimTuple GetXYList(
        const QString& stepName,
        const QString& key,
        const QString& refineLabel,
        const odbResultPositionConst& outputPosition,
        omuPrimTuple& labels
    );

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
    sxyKPytModule(const sxyKPytModule&);
    sxyKPytModule& operator=(const sxyKPytModule&);
    const odbOdb& odb;
};

#endif  // #ifdef sxyKPytModule_h
