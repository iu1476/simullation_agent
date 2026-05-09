#ifndef romArrayString2Double_h
#define romArrayString2Double_h

// Begin local includes
#include <clsExtQuant.h>
#include <QString>
#include <rfmFieldHandle.h>
#include <rfmHandle.h>
#include <rfmDatabase.h>
#include <rfmTable.h>
#include <rfmRow.h>
// End local includes

class romArrayString2Double
{
public:
    romArrayString2Double(rfmDatabase& db) : m_Table(db.Table("##MapString2Double", clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_STRING2DOUBLE", 64))) { };
    romArrayString2Double(rfmDatabase& db, rfmHandle handle) : m_Table(db.Table(handle, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_STRING2DOUBLE", 64))) { };

    inline rfmHandle Handle(void) const { return m_Table.Handle(); };
    inline int        Length(void) const { return m_Table.Length(); };
    inline int        Location(void) const { return m_Table.Location(); };
    inline void       Seek(int rowIndex) { m_Table.Seek(rowIndex); };
    inline int        Snap(void) { return m_Table.Snap(); };
    inline void	    Truncate(int length) { m_Table.Truncate(length); }

    inline int Read(QString& key, double& data)
    {
        if (!m_Table.RowExists())
            return 0;

        const rfmRow row(m_Table.ReadRow());

        key = row.ReadFieldString("Key");
        data = row.ReadFieldDouble("Data");

        return 1;
    };

    inline void Write(const QString& key, const double& data)
    {
        rfmRow row(m_Table.NewRow());
        row.WriteFieldString("Key", key);
        row.WriteFieldDouble("Data", data);
    };

private:
    rfmTable m_Table;

    // These methods are being disabled.
    romArrayString2Double& operator= (const romArrayString2Double&);
    romArrayString2Double(const romArrayString2Double&);
};

#endif