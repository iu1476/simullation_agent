#ifndef romArrayString2Float_h
#define romArrayString2Float_h

// Begin local includes
#include <clsExtQuant.h>
#include <QString>
#include <rfmFieldHandle.h>
#include <rfmHandle.h>
#include <rfmDatabase.h>
#include <rfmTable.h>
#include <rfmRow.h>
// End local includes

class romArrayString2Float
{
public:
    romArrayString2Float(rfmDatabase& db) : m_Table(db.Table("##MapString2Float", clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_STRING2FLOAT", 64))) { };
    romArrayString2Float(rfmDatabase& db, rfmHandle handle) : m_Table(db.Table(handle, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_STRING2FLOAT", 64))) { };

    inline rfmHandle Handle(void) const { return m_Table.Handle(); };
    inline int        Length(void) const { return m_Table.Length(); };
    inline int        Location(void) const { return m_Table.Location(); };
    inline void       Seek(int rowIndex) { m_Table.Seek(rowIndex); };
    inline int        Snap(void) { return m_Table.Snap(); };
    inline void	    Truncate(int length) { m_Table.Truncate(length); }

    inline int Read(QString& key, float& data)
    {
        if (!m_Table.RowExists())
            return 0;

        const rfmRow row(m_Table.ReadRow());

        key = row.ReadFieldString("Key");
        data = row.ReadFieldFloat("Data");

        return 1;
    };

    inline void Write(const QString& key, const float& data)
    {
        rfmRow row(m_Table.NewRow());
        row.WriteFieldString("Key", key);
        row.WriteFieldFloat("Data", data);
    };

private:
    rfmTable m_Table;

    // These methods are being disabled.
    romArrayString2Float& operator= (const romArrayString2Float&);
    romArrayString2Float(const romArrayString2Float&);
};

#endif