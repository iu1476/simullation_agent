#ifndef romArrayString_h
#define romArrayString_h

// Begin local includes
#include <QString>
#include <clsExtQuant.h>
#include <rfmHandle.h>
#include <rfmArrayString.h>
#include <rfmTable.h>
// End local includes

class romArrayString
{
public:
	romArrayString(rfmDatabase& db);
	romArrayString(rfmDatabase& db, rfmHandle handle);
	~romArrayString();

	
	inline rfmHandle Handle(void) const { return m_Table ? m_Table.Handle() : m_Array.Handle(); };
	inline int        Length(void) const { return m_Table ? m_Table.Length() : m_Array.Length(); };
	inline int        Location(void) const { return m_Table ? m_Table.Location() : m_Array.Location(); };
	inline void       Seek(int rowIndex) { if (m_Table) m_Table.Seek(rowIndex); else m_Array.Seek(rowIndex); };
	inline int        Snap(void) { return m_Table ? m_Table.Snap() : m_Array.Snap(); };
	inline void       Flush(void) { if (m_Table) m_Table.Flush(); else m_Array.Flush(); };
	inline void	    Truncate(int length) { if (m_Table) m_Table.Truncate(length); else m_Array.Truncate(length); }

	int Read(QString* data, int size = 1);
	void Write(const QString* data, int size = 1);

private:
	rfmArrayString m_Array;
	rfmTable m_Table;

	// These methods are being disabled.
	romArrayString& operator= (const romArrayString&);
	romArrayString(const romArrayString&);
};

#endif