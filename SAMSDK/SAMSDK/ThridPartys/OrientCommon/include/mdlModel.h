/* -*- mode: c++ -*- */
#ifndef mdlModel_h
#define mdlModel_h

// Begin local includes

#include <omuPrimEnum.h>


enum mdlModelTypeEnm
{
	mdl_MODEL_TYPES_ALL     = 0x00000000,
	mdl_MODEL_TYPES_STD_XPL = 0x00000001,
    mdl_MODEL_TYPES_CFD     = 0x00000002,
    mdl_MODEL_TYPES_EMAG    = 0x00000004
};



// For the time being this class is just a repository for constants to 
// be used in both the kernel and the GUI.
// (Note that bas cannot be included in the GUI.)

class mdlModel
{
public:
    // enums
    enum RestartIncEnm { STEP_END = -2 };
    enum FormulationEnm { NOT_SET, SCATTERED, TOTAL };

    // commands
    static const char* nameCmd();
    static const char* descriptionCmd();

    static const char* solverVersionCmd();

    static const char* absoluteZeroCmd();
    static const char* stefanBoltzmannCmd();
    static const char* universalGasCmd();
    static const char* waveFormulationCmd();

    static const char* restartJobCmd();
    static const char* restartStepCmd();
    static const char* restartIncrementCmd();
    static const char* endRestartStepCmd();

    static const char* globalJobCmd();
    static const char* shellToSolidCmd();
    static const char* lastChangedCountCmd();
    static const char* keywordBlockCmd();
    
    static const char* modelTypeCmd();
};

// symbolic constants
typedef omuPrimEnum<mdlModel::RestartIncEnm,1>  mdlRestartIncConst;
typedef omuPrimEnum<mdlModel::FormulationEnm,1> mdlModelFormulationConst;
typedef omuPrimEnum<mdlModelTypeEnm,1> mdlModelTypeConst;

#endif  // #ifdef mdl_Model_h
