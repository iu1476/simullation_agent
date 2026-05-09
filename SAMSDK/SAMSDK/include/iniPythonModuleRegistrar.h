#ifndef iniPythonModuleRegistrar_h
#define iniPythonModuleRegistrar_h

// This singleton class provides a mechanism to connect Python modules
// written at SAM in C++ to connect to our initialization/finalization
// scheme. In the initModule function, add the following:
//
//  void fac_initialize(int&);
//  void fac_finalize(int&);
//  iniPythonModuleRegistrar::Instance().Register(fac_initialize,fac_finalize);
//
// Take care that the declarations are not placed with an extern "C" block!

// Begin local includes
#include <omiSingleton.h>
#include <iniRecord.h>

class iniPythonModuleRegistrar : public omiSingleton<iniPythonModuleRegistrar> 
{
    friend class omiSingleton<iniPythonModuleRegistrar>;

    iniPythonModuleRegistrar();

    iniRecord* registry;

public:
    ~iniPythonModuleRegistrar();
    void Register(inifunction initialize, inifunction finalize);
};

#endif /* iniPythonModuleRegistrar_h */
