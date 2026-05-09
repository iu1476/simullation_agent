// -*- Mode: C++ -*-
#ifndef gslPersistentMatrix_h
#define gslPersistentMatrix_h
// Begin local includes
#include <gslMatrix.h>
#include <clsUid.h>

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// This is a gslMatrix that is persistent.
class gslPersistentMatrix : public gslMatrix
{
public:
    gslPersistentMatrix() {}
    explicit gslPersistentMatrix( const gslMatrix &mtx ): gslMatrix(mtx) {}
    void operator = ( const gslMatrix &mtx ) { *static_cast<gslMatrix*>(this) = mtx; }

    typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    gslPersistentMatrix(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
    clsUid m_ArrayClsUid;
};


#endif
