/* -*- mode: c++ -*- */
#ifndef omuExtendableIntObj_h
#define omuExtendableIntObj_h

//
// Forward declarations
//
template <class InterfaceObj> class omuFragment;

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <omuListInterfaceObj.h>
#include <omiSingleton.h>

//
// Class definition
//

template <class InterfaceObj>
class omuExtendableIntObj : public omuInterfaceObj
{
public:

    typedef omuPrimitive* (InterfaceObj::*methodFunc)(omuArguments &) const;
    typedef omuPrimitive* (InterfaceObj::*getmemberFunc)(void) const;
    typedef omuPrimitive* (InterfaceObj::*setmemberFunc)(omuArguments &) const;

    struct methodTable {
        const char *methodName;
        methodFunc method;
        
    };
    struct memberTable {
        const char *memberName;
        getmemberFunc getfunc;
        setmemberFunc setfunc;
    };
    //
    // You must supply a specialization for these static members.
    // Note that the last row of each of the two Table members 
    // must contain all zero (null) values.
    //
    static const char* name;
    static const methodTable methods[];
    static const memberTable members[];
 
    omuExtendableIntObj();
    omuExtendableIntObj( const omuShortcut & sc );

    static const char *TypeName();

    // The following methods are overridden to search the tables of each 
    // fragment.
    virtual bool IsMethod(const char*) const;

    virtual omuPrimitive *CallMethod(const char *path, const char *methodName, omuArguments &args) const;

    virtual omuPrimitive *GetMember(const char *memberName) const;
   
    virtual omuPrimitive *SetMember(const char *memberName, omuArguments &args) const;

    virtual void DeleteMember(const QString &memberName) const;


    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive *Copy() const;

    //
    // return list with names of member/method functions
    //
    virtual cowListString MemberList() const;

    virtual cowListString MethodList() const;

    // The following static and inline method are for compatibility
    // with the old fragment scheme:

    static void RegisterFragment(const omuFragment<InterfaceObj>*); 

    // The PushState method must be specialized
    void PushState(omuInterfaceObj*) const;

    // allow fragments to modify command path for queries
    virtual QString CommandPath(const QString &, const QString &, omuArguments &args) const;


    // This template maintains a class registration list for a set of
    // interface object classes.
    //
    class Registry : public omiSingleton<Registry> {
        friend class omiSingleton<Registry>;
        friend class omuExtendableIntObj<InterfaceObj>;
        Registry() {}
        omuListInterfaceObj list;
    };

    // Give access to the list of fragments that are registerd with
    // this inteface object.
    omuListInterfaceObjIT RegistryIterator() const;

    // Should the given method be journaled?
    virtual bool ShouldJournal(const QString &method) const;

private:

    class Fragment
{
    public:
         Fragment(omuInterfaceObjP prototype, 
                  const omuExtendableIntObj<InterfaceObj>& parent) :
                  frag((InterfaceObj*)prototype->Copy()) {
                  parent.PushState(frag);
         }
        ~Fragment() { delete frag; }
        const omuInterfaceObj* operator->() { return frag; }
    private:
        omuInterfaceObj* frag;
    };

    inline omuPrimitive *FallThru(const char *) const;
};

#endif  // omu_ExtendableIntObj_h
