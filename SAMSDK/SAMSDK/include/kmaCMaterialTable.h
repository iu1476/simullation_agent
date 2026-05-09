/*   -*- mode: c++ -*-   */
#ifndef kmaCMaterialTable_h
#define kmaCMaterialTable_h

// Includes

// Begin local includes

#include <cowCOW.h>
#include <QString>
#include <cow2DArrayDouble.h>
#include <clsxp2DArrayDouble.h>

#include <typTypeTag.h>
#include <clsUid.h>
#include <clsIntCOW.h>


// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

class kmaCMaterialTable
{
public:
    kmaCMaterialTable();
    kmaCMaterialTable(const cow2DArrayDouble& materialTable);
    kmaCMaterialTable(int row, int col);
    ~kmaCMaterialTable();

    const cow2DArrayDouble& ConstGetArray() const { return table; }
    cow2DArrayDouble& GetArray() { return table; }
    const double& ConstGet(int i, int j) const { return table.ConstGet(i, j); }
    double& Get(int i, int j) { return table.Get(i, j); }
    int Rows() const { return table.Rows(); }
    int Cols() const { return table.Cols(); }
    void Sort(int ndep);
    void AssertValid() const;

    void AllowEmptyFirstRow(bool aa = true) { allowEmptyFirstRow = aa; }
    bool IsEmptyFirstRowAllowed() { return allowEmptyFirstRow; }

    bool operator == (const kmaCMaterialTable&);
    bool operator != (const kmaCMaterialTable&);

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    clsxp2DArrayDouble table;
    bool allowEmptyFirstRow;


public: // Database interface
    kmaCMaterialTable(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
};

COWCOW_DECL(kmaCMaterialTable);

#endif /* kmaCMaterialTable_h */
