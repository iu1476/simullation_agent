#ifndef mduCModule_h
#define mduCModule_h

#ifdef WIN32
#define DSOEXT          ".dll"
#define DSOPATHDELIM    ";"
#else
#define DSOEXT          ".so"
#define DSOPATHDELIM    ":"
#endif
// Begin local includes

class mduCModule
{
public:

    // Destructor:
    virtual ~mduCModule();

    // Static members:
    // DSO directory
    static const char* dsoDir() { return "/exec/"; }
    // DSO file extension
    static const char* dsoExt() { return DSOEXT; }
    // delimiter for directories in DSO search path
    static const char* dsoPathDelimiter() { return DSOPATHDELIM; }
    // DSO search path vairable
    static const char* dsoPathVar() { return "SAM_PATH"; }
    // DSO name prefix
    static const char* dsoPrefix() { return "SAM"; }

protected:
    mduCModule() {}  // Only derivatives of this class may be instanced.
};

#endif /*mduCModule_h*/