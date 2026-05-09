#ifndef romArrayString2Uint_h
#define romArrayString2Uint_h

// Begin local includes
#include <clsExtQuant.h>
#include <QString>
#include <rfmFieldHandle.h>
#include <rfmHandle.h>
#include <rfmDatabase.h>
#include <rfmTable.h>
#include <rfmRow.h>
// End local includes

class romArrayString2Uint
{
public:
    romArrayString2Uint(rfmDatabase& db) : m_Table(db.Table("##MapString2Int", clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_STRING2UINT", 64))) { };
    romArrayString2Uint(rfmDatabase& db, rfmHandle handle) : m_Table(db.Table(handle, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_STRING2UINT", 64))) { };

    inline rfmHandle Handle(void) const { return m_Table.Handle(); };
    inline int        Length(void) const { return m_Table.Length(); };
    inline int        Location(void) const { return m_Table.Location(); };
    inline void       Seek(int rowIndex) { m_Table.Seek(rowIndex); };
    inline int        Snap(void) { return m_Table.Snap(); };
    inline void	    Truncate(int length) { m_Table.Truncate(length); }

    inline int Read(QString& key, unsigned int& data)
    {
        if (!m_Table.RowExists())
            return 0;

        const rfmRow row(m_Table.ReadRow());

        key = row.ReadFieldString("Key");
        int d = row.ReadFieldInt("Data");
        data = *(unsigned int*)&d;

        return 1;
    };

    inline void Write(const QString& key, const unsigned int& data)
    {
        rfmRow row(m_Table.NewRow());
        row.WriteFieldString("Key", key);
        row.WriteFieldInt("Data", *(int*)&data);
    };

private:
    rfmTable m_Table;

    // These methods are being disabled.
    romArrayString2Uint& operator= (const romArrayString2Uint&);
    romArrayString2Uint(const romArrayString2Uint&);
};

#endif