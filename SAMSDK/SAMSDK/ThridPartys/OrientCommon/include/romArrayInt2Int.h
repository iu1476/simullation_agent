#ifndef romArrayInt2Int_h
#define romArrayInt2Int_h

// Begin local includes
#include <clsExtQuant.h>

#include <rfmFieldHandle.h>
#include <rfmHandle.h>
#include <rfmDatabase.h>
#include <rfmTable.h>
#include <rfmRow.h>
// End local includes

class romArrayInt2Int
{
public:
    romArrayInt2Int(rfmDatabase& db) : m_Table(db.Table("##MapInt2Int", clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_INT2INT", 64))) { };
    romArrayInt2Int(rfmDatabase& db, rfmHandle handle) : m_Table(db.Table(handle, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_INT2INT", 64))) { };

    inline rfmHandle Handle(void) const { return m_Table.Handle(); };
    inline int        Length(void) const { return m_Table.Length(); };
    inline int        Location(void) const { return m_Table.Location(); };
    inline void       Seek(int rowIndex) { m_Table.Seek(rowIndex); };
    inline int        Snap(void) { return m_Table.Snap(); };
    inline void	    Truncate(int length) { m_Table.Truncate(length); }

    inline int Read(int& key, int& data)
    {
        if (!m_Table.RowExists())
            return 0;

        const rfmRow row(m_Table.ReadRow());

        key = row.ReadFieldInt("Key");
        data = row.ReadFieldInt("Data");

        return 1;
    };

    inline void Write(const int& key, const int& data)
    {
        rfmRow row(m_Table.NewRow());
        row.WriteFieldInt("Key", key);
        row.WriteFieldInt("Data", data);
    };

private:
    rfmTable m_Table;

    // These methods are being disabled.
    romArrayInt2Int& operator= (const romArrayInt2Int&);
    romArrayInt2Int(const romArrayInt2Int&);
};

#endif