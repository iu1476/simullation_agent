// -*- Mode: C++ -*-
#ifndef annCNamedAnchor_h
#define annCNamedAnchor_h

// Begin local includes
#include <annCAnchor.h>
#include <annCEnums.h>

// This class represents an anchor placed in an enumerated location.
class annCNamedAnchor : public annCAnchor
{
public:

	// Constructor
	annCNamedAnchor();
	annCNamedAnchor(annCRelativePositionEnm p);

	// Virtual copy
	virtual annCAnchor* Copy() const;

	// Members

	annCRelativePositionEnm position;

public: // Messaging/database interface

	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

	// DDB persistence
	annCNamedAnchor(const clsReadVisitor& rv);
	virtual void DBWrite(const clsWriteVisitor& wv) const;
	static void InitializeMetadata(clsClassRegistrar& reg);

private:
	clsUid m_ClsUid;
};

#endif