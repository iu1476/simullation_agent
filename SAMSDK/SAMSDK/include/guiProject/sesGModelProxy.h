/* -*- mode: c++ -*- */
#ifndef sesGModelProxy_h
#define sesGModelProxy_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: sesGModelProxy.h
//
// Description: Proxy for model attributes
//

// Includes

// Begin Local Includes

#include <qryGProxy.h>
#include <QString>
#include <mdlModel.h>

// Forward declarations

class qryGContext;

// Class definition

class sesGModelProxy : public qryGProxy
{
public:

    sesGModelProxy(const qryGContext& context);
    ~sesGModelProxy();

    // Queries to data members
    QString Description();
    double AbsoluteZero();
    double StefanBoltzmann();
    double UniversalGas();
    QString RestartJob();
    QString RestartStep();
    int RestartIncrement();
    bool EndRestartStep();
    QString GlobalJob();
    bool ShellToSolid();
    mdlModel::FormulationEnm WaveFormulation();
    mdlModelTypeConst ModelTypeAsEnum();
    int ModelType();

    // checks if there is an assembly, sets the dictionary and returns 1
    // if present otherwise returns 0
    int GetAssemDict(omuPrimDictionary<QString>& retVal);
};

#endif