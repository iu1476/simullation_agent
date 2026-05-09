// -*- Mode: C++ -*-
#ifndef annCPoint3DAnchor_h
#define annCPoint3DAnchor_h

// Begin local includes
#include <annCAnchor.h>

// This class represents an anchor placed at a projection of a 3D point.
class annCPoint3DAnchor : public annCAnchor
{
public:

    // Constructor
    annCPoint3DAnchor();
    annCPoint3DAnchor(double px, double py, double pz);

    // Virtual copy
    virtual annCAnchor* Copy() const;

    // Members

    double positionX; // 16, 2
    double positionY; // 24, 3
    double positionZ; // 32, 4

public: // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    annCPoint3DAnchor(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

#endif