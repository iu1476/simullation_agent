#ifndef romArrayInt2String_h
#define romArrayInt2String_h

// Begin local includes
#include <QString>
#include <clsExtQuant.h>
#include <rfmFieldHandle.h>
#include <rfmHandle.h>
#include <rfmDatabase.h>
#include <rfmTable.h>
#include <rfmRow.h>
// End local includes

class romArrayInt2String
{
public:
    romArrayInt2String(rfmDatabase& db) : m_Table(db.Table("##MapInt2String", clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_INT2STRING", 64))) { };
    romArrayInt2String(rfmDatabase& db, rfmHandle handle) : m_Table(db.Table(handle, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_INT2STRING", 64))) { };

    inline rfmHandle Handle(void) const { return m_Table.Handle(); };
    inline int        Length(void) const { return m_Table.Length(); };
    inline int        Location(void) const { return m_Table.Location(); };
    inline void       Seek(int rowIndex) { m_Table.Seek(rowIndex); };
    inline int        Snap(void) { return m_Table.Snap(); };
    inline void	    Truncate(int length) { m_Table.Truncate(length); }

    inline int Read(int& key, QString& data)
    {
        if (!m_Table.RowExists())
            return 0;

        const rfmRow row(m_Table.ReadRow());

        key = row.ReadFieldInt("Key");
        data = row.ReadFieldString("Data");

        return 1;
    };

    inline void Write(const int& key, const QString& data)
    {
        rfmRow row(m_Table.NewRow());
        row.WriteFieldInt("Key", key);
        row.WriteFieldString("Data", data);
    };

private:
    rfmTable m_Table;

    // These methods are being disabled.
    romArrayInt2String& operator= (const romArrayInt2String&);
    romArrayInt2String(const romArrayInt2String&);
};

#endif