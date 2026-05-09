/*   -*- mode: c++ -*-   */
#ifndef mdlPropertyTable_h
#define mdlPropertyTable_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: mdl_PropertyTable
//
// Description: Property table made from a cow_2DArrayDouble
//

// Begin local includes
#include <clsxp2DArrayDouble.h>
#include <QString>
#include <typTypeTag.h>
#include <cowCOW.h>
#include <clsIntCOW.h>

class clsClassRegistrar;

// Class definition

class mdlPropertyTable 
{
public:
	mdlPropertyTable();
	mdlPropertyTable(const cow2DArrayDouble& materialTable);
	mdlPropertyTable(int row, int col);
	~mdlPropertyTable();
	virtual mdlPropertyTable *Copy() const;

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

	bool operator == (const mdlPropertyTable&) const;
	bool operator != (const mdlPropertyTable& rhs) const { return !(*this == rhs); }

	// Messaging/database interface

	virtual typTypeTag     DynTypeId() const;
	static typTypeTag      TypeId();

	// DDB Pers Interface
	mdlPropertyTable(const clsReadVisitor& rv);
	static void CowDtor(clsIntCOW* cow);
	static void InitializeMetadata(clsClassRegistrar& reg);
	void DBWrite(const clsWriteVisitor& wv) const;

private:
	clsxp2DArrayDouble table;
	bool allowEmptyFirstRow;
	clsUid m_ClsUid; // object identifier for odb
};

COWCOW2_DECL(mdlPropertyTable, cowVirtual);


#endif /* mdl_PropertyTable_h */
