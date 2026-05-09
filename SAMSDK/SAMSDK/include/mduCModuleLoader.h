#ifndef mduCModuleLoader_h
#define mduCModuleLoader_h


// Begin local includes
#include <QString>

//
// Forward Declarations
//
class mduCModule;
class mduGModuleManagerRole;

class mduCModuleLoaderBase
{
public:
    void Load();
    QString GetModuleName() { return moduleName; };

    typedef mduCModule* (*functor)();
    static void Register(const QString& name, functor getModule);
    static void Finalize();

protected:
    mduCModuleLoaderBase(const QString& name);
    ~mduCModuleLoaderBase();

    mduCModule* module;
private:
    QString moduleName;
};

template <class Primary>
class mduCModuleLoaderPrimary : public mduCModuleLoaderBase
{
public:
    mduCModuleLoaderPrimary(const QString& name)
        : mduCModuleLoaderBase(name) {}
    Primary* GetModule() { return (Primary*)module; }
    void SetModule(Primary* leaf) { module = leaf; }
};

template <class Primary, class Leaf>
class mduCModuleLoader
{
public:
    static mduCModule* getModule();
};

#endif /*mduCModuleLoader_h*/
