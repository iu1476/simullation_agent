#ifndef romArrayInt2Float_h
#define romArrayInt2Float_h

// Begin local includes
#include <clsExtQuant.h>

#include <rfmFieldHandle.h>
#include <rfmHandle.h>
#include <rfmDatabase.h>
#include <rfmTable.h>
#include <rfmRow.h>
// End local includes

class romArrayInt2Float
{
public:
    romArrayInt2Float(rfmDatabase& db) : m_Table(db.Table("##MapInt2Float", clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_INT2FLOAT", 64))) { };
    romArrayInt2Float(rfmDatabase& db, rfmHandle handle) : m_Table(db.Table(handle, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_INT2FLOAT", 64))) { };

    inline rfmHandle Handle(void) const { return m_Table.Handle(); };
    inline int        Length(void) const { return m_Table.Length(); };
    inline int        Location(void) const { return m_Table.Location(); };
    inline void       Seek(int rowIndex) { m_Table.Seek(rowIndex); };
    inline int        Snap(void) { return m_Table.Snap(); };
    inline void	    Truncate(int length) { m_Table.Truncate(length); }

    inline int Read(int& key, float& data)
    {
        if (!m_Table.RowExists())
            return 0;

        const rfmRow row(m_Table.ReadRow());

        key = row.ReadFieldInt("Key");
        data = row.ReadFieldFloat("Data");

        return 1;
    };

    inline void Write(const int& key, const float& data)
    {
        rfmRow row(m_Table.NewRow());
        row.WriteFieldInt("Key", key);
        row.WriteFieldFloat("Data", data);
    };

private:
    rfmTable m_Table;

    // These methods are being disabled.
    romArrayInt2Float& operator= (const romArrayInt2Float&);
    romArrayInt2Float(const romArrayInt2Float&);
};

#endif