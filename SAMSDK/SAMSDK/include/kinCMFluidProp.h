/*   -*- mode: c++ -*-   */
#ifndef kinCMFluidProp_h
#define kinCMFluidProp_h

// Includes

// Begin local includes

#include <dtmCDatumRef.h>
#include <kinCOtherIP.h>
#include <kinCSymConst.h>
#include <typTypeTag.h>
#include <mdlPropertyTable.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition

class kinCMFluidProp : public kinCOtherIP
{
public:
	kinCMFluidProp();
	~kinCMFluidProp();

	virtual kinCInteractionProperty* Copy() const;

	// Services

	virtual TypeEnm Type() const;     // Other iteraction property type
	virtual void AssertValid() const; // Consistency checking

	// Data members
	
	dtmCDatumRef csys;
	double height;
	double density;
	bool   freeSurface;

	// Static data members

	static const char* constructorCmd();
	static const char* setParametersCmd();


	static const char* coordinateSystemCmd();
	static const char* heightCmd();
	static const char* densityCmd();
	static const char* freeSurfaceCmd();


	// Messaging/database interface
	virtual typTypeTag     DynTypeId() const;
	static typTypeTag      TypeId();

	// DDB persistence
	kinCMFluidProp(const clsReadVisitor& rv);
	static void* Ctor(clsReadVisitor& rv);
	virtual void DBWrite(const clsWriteVisitor& wv) const;
	static void InitializeMetadata(clsClassRegistrar& reg);

private:
	clsUid m_ClsUid;
};
#endif
