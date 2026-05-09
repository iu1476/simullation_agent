/* -*- mode: c++ -*- */
#ifndef kcoKMPCIntObj_h
#define kcoKMPCIntObj_h

// Begin Local Includes
#include <kcoKConstraintIntObj.h>
#include <kcoCMPC.h>

class kcoKMPCIntObj: public kcoKConstraintIntObj
{
public:
    kcoKMPCIntObj();
    kcoKMPCIntObj(const kcoKConstraintShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    // Methods
    omuPrimitive* SetValues(omuArguments&);
	//omuPrimitive* SetParameters(omuArguments&);

    // Non-propagating members
    omuPrimitive* GetSurface() const;
    omuPrimitive* GetRefPoint() const;
    omuPrimitive* GetInfluenceRadius() const;
    omuPrimitive* GetMPCType() const;
    omuPrimitive* GetUserMode() const;
    omuPrimitive* GetUserType() const;

    void ReadParameters(omuArguments &args, kcoCMPC &mpc, const bool inCreateMode );
private:

	void SetMPCMethodsMembers();

	static omuInterfaceObj::methodTable MPCMethods[];
	static omuInterfaceObj::memberTable MPCMembers[];
};
#endif  // #ifdef kcoK_MPCIntObj_h

