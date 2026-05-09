/*   -*- mode: c++ -*-   */
#ifndef kfdKFieldIntObj_h
#define kfdKFieldIntObj_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: kfdKFieldIntObj.h
//

// Includes

// Begin local includes
#include <kfdCField.h>
#include <kfdKFieldShortcut.h>
#include <omuMemberIntObj.h>

// Forward declarations

// Class definition
class kfdKFieldIntObj: public omuMemberIntObj
{
public:
    kfdKFieldIntObj();
    kfdKFieldIntObj(const omuShortcut &);

    ~kfdKFieldIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    // Member functions
    //omuPrimitive* GetDescription() const;

    static const char* TypeName() { return kfdCField::typeNameCmd(); }

    // Helper Functions
    virtual void ReadParameters(kfdCField &field, omuArguments &args, const bool inEditMode=false);
    virtual void CheckField( const kfdCField &field, const QString &modelName )
         { return; }

private:
};


#endif
