/*   -*- mode: c++ -*-   */
#ifndef aifMaterialTable_h
#define aifMaterialTable_h

//
// File Name: aifMaterialTable
//
// Description: Material table class for the aif classes.
//

// Includes

// Begin local includes
//#include <memAllocationOperators.h>

#include <cow2DArrayDouble.h>
#include <cow2DArrayString.h>
#include <kmaCMaterialTable.h>
#include <cowListInt.h>

class QTextStream;

// Forward declarations

// Class definition

//class aifMaterialTable  : public mem_AllocationOperators
class aifMaterialTable 
{
  public:
    aifMaterialTable (kmaCMaterialTable matTable, int dep=0, bool temp=false);
    aifMaterialTable(cow2DArrayDouble matTable, int dep=0, bool temp=false);
    ~aifMaterialTable();

    void ReplaceColumnData(int col, double value, QString replacement);

    void InsertEmptyColumn(int col) ;
    void SwapColumns(int, int );
    void SetExtraRows(bool on=true) { extraRows = on; }

    void SkipColumns(const cowListInt &columnNumbers) {skipColumns = columnNumbers;};
    friend QTextStream& operator << (QTextStream&, const aifMaterialTable&);

  private:
    cow2DArrayDouble table; // 0, 0
    int dependencies; // 16, 4
    bool temperature; // 20, 20
    cow2DArrayString stringTable; // 24
    cowListInt skipColumns; // 40
    bool extraRows;	// 72, special case output handling

    void Print(QTextStream& output) const;
    QString ConvertDouble(double d, int width, int precision);
    void PopulateStringTable(cow2DArrayDouble table);
};

QTextStream& operator<<(QTextStream &pp,cow2DArrayDouble& table);


#endif /* aifMaterialTable_h */
