/* -*- mode: c++ -*- */
#ifndef aifOutput_h
#define aifOutput_h

///////////////////////////////////////////////////////////////////////////////
//
//  File name: aifOutput.h
//
//  Description:  Printer class for odb output (*OUTPUT)
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <korCOdbChannel.h>
#include <korCOdbRequest.h>

// Forward declarations

// Class definition

class aifOutput : public akwKeyword
{
public:

    // FREQUENCY-based
    aifOutput(const korCOdbChannel&,
        korCOdbRequestTypeConst,
        int,
        bool defaultVariables,
        bool allVar,
        typTypeTag procType,
        const QString& filterName,
        const QString& sensorName);

    // MODES-based
    aifOutput(const korCOdbChannel&,
        korCOdbRequestTypeConst,
        cowListInt,
        bool defaultVariables,
        bool allVar,
        typTypeTag procType,
        const QString& filterName,
        const QString& sensorName);

    // NUMBER_INTERVALS-based
    aifOutput(const korCOdbChannel&,
        korCOdbRequestTypeConst,
        int,   // number intervals
        bool,  // time marks (TRUE=exact)
        bool defaultVariables,
        bool allVar,
        double timePeriod,
        typTypeTag procType,
        const QString& filterName,
        const QString& sensorName);

    // TIME_INTERVAL-based
    aifOutput(const korCOdbChannel&,
        korCOdbRequestTypeConst,
        double,
        bool, // timeMarks
        bool defaultVariables,
        bool allVar,
        typTypeTag procType,
        const QString& filterName,
        const QString& sensorName);

    // TIME_POINT-based
    aifOutput(const korCOdbChannel&,
        korCOdbRequestTypeConst,
        const QString&,
        bool, // timeMarks
        bool defaultVariables,
        bool allVar,
        typTypeTag procType,
        const QString& filterName,
        const QString& sensorName);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;


    // True if the output request will generate requests

    bool Active() const;

private:

    const int frequency;                 //8
    const int numIntervals;              //12
    const bool timeMarks;                //16
    const QString filter;                //24
    const QString timePoint;             //32
    const double timeInterval;           //40
    cowListInt modes;                    //64
    korCOdbRequestTypeConst type;         //96
    const bool defaultVariables;        //152
    const bool allVariables;            //153
    const double timePeriod;            //160
    const typTypeTag procedureType;     //168

    const korCOdbChannel channel;        //176
    const QString sensor;                //216

};

#endif // end of the definition of 'aifOutput' class
