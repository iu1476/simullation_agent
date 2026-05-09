#ifndef omiSingletonExplicit_h
#define omiSingletonExplicit_h

// This file defines a class template, which provides a uniform interface
// to enforce singleton behavior for its instance classes. All public
// access to a singleton class must invoke the static Instance method
// provided by this template. For example:
// 
//    fac_Class::Instance().Methods(args);
// 
// This singleton form requires that some agent take responsibility to
// construct the object explicitly. The omi_Singleton form is preferred.
// Use the more complicated Explicit form only when the class requires
// specific arguments for construction or it must be constructed at a
// specific point during execution.
//
// A singleton class must be declared as follows. The class must inherit
// from its singleton instance. The class must provide a constructor.
// This must be declared private, it must be the only constructor, and
// the agent must be declared a friend, so that only the agent 
// template can construct an object. For example:
// 
//    class fac_Class : public omi_SingletonExplicit<fac_Class> {
//        friend class fac_Agent;
//        fac_Class(parameter_list);
// 
// A singleton class must explicitly instantiate it singleton interface
// by including its class header file and this template's implementation
// file, followed by an explicit instantiator. For example:
// 
//    #include <fac_Class.h>
//    #include <omi_SingletonExplicit.T>
//    OMI_SINGLETONEXPLICIT(fac_Class);
//
// A singleton class must be finalized within the fac_initialize.C file
// of its facility by calling the static Finalize method provided by this
// template. For example:
// 
//    #include <fac_Class.h>
//    /// End of Headers ///
// 
//    /// Begin Facility Finalization ///
//    fac_Class::Finalize();
//    /// End Facility Finalization ///
// 
// 

// Begin local includes
#include <omiSingletonBase.h>

template <class Class>
class omiSingletonExplicit : public omiSingletonBase<Class> {
public:
    // The Instance method must be out-of-line to avoid the need to
    // export the static data member.
    //
    static Class& Instance();
};

#define OMISINGLETONEXPLICIT(Class) \
template class omiSingletonBase<Class>; \
template class omiSingletonExplicit<Class>

#endif /* omiSingletonExplicit_h */
