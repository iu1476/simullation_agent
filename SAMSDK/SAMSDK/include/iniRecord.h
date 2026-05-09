#ifndef iniRecord_h
#define iniRecord_h

// This class provides a mechanism to record a facility for finalization.
// The specified fac_finalize function is called when this object is destroyed.
//
// This class was designed for use by ini_PythonModuleRegistrar.

// Begin local includes

typedef void (*inifunction)(int&);

class iniRecord
{
    friend class iniPythonModuleRegistrar; // Set activeFacilities

    static int* activeFacilities;
    inifunction finalize;
    iniRecord* next;

    // This must be the unique holder of a module's finalize function.
    // So, suppress copy semantics.
    iniRecord(const iniRecord&);
    iniRecord& operator=(const iniRecord&);

public:
    iniRecord(inifunction final, iniRecord* nxt)
        : finalize(final), next(nxt) {}
    ~iniRecord();
};

#endif /* ini_Record_h */