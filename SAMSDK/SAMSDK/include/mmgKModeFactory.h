/* -*- mode: c++ -*- */
#ifndef mmgKModeFactory_h
#define mmgKModeFactory_h

//
// Begin Local Includes
//
#include <modCModeFactory.h>
#include <omiSingleton.h>
#include <cowMap.h>
#include <cowList.h>
#include <QString>


//
// Forward declarations
//

// list typedefs
typedef modCModeFactory* kfactoryP;
COWLIST_ITER_DECL(kfactoryP, KfactoryListType)
COWMAP_ITER_DECL(QString, KfactoryListType, Fac2KFactoryMap)

//
// Class definition
//

class mmgKModeFactory : public modCModeFactory,
    public omiSingleton<mmgKModeFactory>
{
    friend class omiSingleton<mmgKModeFactory>;

public:

    // mode name
    virtual modCMode* MakeProcedure(const QString&) const;

    void RegisterFactory(QString _facTag, kfactoryP _fact);

    // 
    // There is a static mapping table defined by this class, it must
    // be initialize and finalized through the facility's initialize and
    // finalize function.
    //
    static void Finalize();

private:
    mmgKModeFactory();
    Fac2KFactoryMap factoryMap;
};

#endif  // #ifdef mmgKModeFactory_h