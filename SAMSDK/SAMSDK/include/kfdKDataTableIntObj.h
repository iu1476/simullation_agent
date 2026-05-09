/*   -*- mode: c++ -*-   */
#ifndef kfdKDataTableIntObj_h
#define kfdKDataTableIntObj_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: kfdKDataTableIntObj.h
//

// Includes

// Begin local includes
#include <kfdCDataTable.h>
#include <omuMemberIntObj.h>
#include <omuPrimTuple.h>
#include <basShortcut.h>

// Forward declarations
basSHORTCUT_DECL(kfdCDataTable, kfdKDataTableShortcut);

// Class definition
class kfdKDataTableIntObj: public omuMemberIntObj
{
public:
    kfdKDataTableIntObj();
    kfdKDataTableIntObj(const kfdKDataTableShortcut &);

    ~kfdKDataTableIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    // Member functions
    static const char* TypeName();
    omuPrimitive* GetInstanceName() const;
    omuPrimitive* GetWidth() const;
    omuPrimitive* GetDomain() const;
    omuPrimitive* GetTable() const;

    // Query
    QString Repr() const;
    QString FullRepr() const;
    QString AsString(int depth) const;
    const kfdKDataTableShortcut& Shortcut() const { return shortcut; }
    const omuShortcut &BaseShortcut() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;


    // Helper Functions
    static void ReadParameters(kfdCDataTable &field, omuPrimTuple &args,
                               const bool sortData, const bool inEditMode);
    virtual void CheckField( const kfdCDataTable &field, const QString &modelName )
         { return; }

protected:
    // Auxiliary methods
    kfdKDataTableShortcut shortcut;

private:

};

#endif
