/*   -*- mode: c++ -*-   */
#ifndef kloCShellEdgeLoad_h
#define kloCShellEdgeLoad_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kloCShellEdgeLoad.h
//
// Description:  ShellEdgeLoad class definition.
//

// Includes

// Begin local includes

#include <kloCTraction.h>
#include <dtmCDatumRef.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for ShellEdgeLoad state class

class kloCShellEdgeLoadState: public kloCTractionState
{
public:

    kloCShellEdgeLoadState();
    virtual kloCLoadState* Copy() const;

    // Services

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static const char*  pythonTypeName();



    // Data members

    // DDB persistence
    kloCShellEdgeLoadState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};



// Class definition for complete pressure load

class kloCShellEdgeLoad: public kloCTraction
{
public:

    kloCShellEdgeLoad();
    virtual kloCLoad* Copy() const;

    enum ShellEdgeLoadTractionEnm { NORMAL, TRANSVERSE, SHEAR, MOMENT, GENERAL };

    const kloCShellEdgeLoadState& ConstGetState(const QString& stepName) const;

    // Class data members

    static const char*  constructorCmd();
    static const char*  tractionCmd(); 

    static inline ShellEdgeLoadTractionEnm tractionDef();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();



    kloCShellEdgeLoad * DeepCopy() const
    { return (kloCShellEdgeLoad*)(this->kloCLoad::DeepCopy()); }


    virtual void AssertValid() const;

    // Data Members
    ShellEdgeLoadTractionEnm traction; // 400, 100

    // DDB persistence
    kloCShellEdgeLoad( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

// Type symbolic constant

typedef omuPrimEnum<kloCShellEdgeLoad::ShellEdgeLoadTractionEnm,1> kloCShellEdgeLoadTractionConst;


inline kloCShellEdgeLoad::ShellEdgeLoadTractionEnm kloCShellEdgeLoad::tractionDef() {
    return kloCShellEdgeLoad::NORMAL;
}

#endif
/* kloCShellEdgeLoad_h */
