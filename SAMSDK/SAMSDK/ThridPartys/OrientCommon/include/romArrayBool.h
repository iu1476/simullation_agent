#ifndef romArrayBool_h
#define romArrayBool_h

// Begin local includes
#include <clsExtQuant.h>
#include <rfmDatabase.h>
#include <rfmArrayInt.h>
// End local includes

class romArrayBool
{
public:
    romArrayBool(rfmDatabase& db)
        : m_Array(db.ArrayInt(1, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_ARRAY_BOOL", 8)))
    { };
    romArrayBool(rfmDatabase& db, rfmHandle handle)
        : m_Array(db.ArrayInt(handle, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_ARRAY_BOOL", 8)))
    { };

    inline rfmHandle Handle(void) const { return m_Array.Handle(); };
    inline int        Length(void) const { return m_Array.Length(); };
    inline int        Location(void) const { return m_Array.Location(); };
    inline void       Seek(int rowIndex) { m_Array.Seek(rowIndex); };
    inline int        Snap(void) { return m_Array.Snap(); };
    inline void       Flush(void) { m_Array.Flush(); };
    inline void	    Truncate(int length) { m_Array.Truncate(length); }

    int  Read(bool* data, int size = 1);
    void Write(const bool* data, int size = 1);

private:
    rfmArrayInt m_Array;

    // These methods are being disabled.
    romArrayBool& operator= (const romArrayBool&);
    romArrayBool(const romArrayBool&);
};

#endif