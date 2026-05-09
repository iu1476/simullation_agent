#ifndef romArrayInt_h
#define romArrayInt_h

// Begin local includes
#include <clsExtQuant.h>
#include <rfmDatabase.h>
#include <rfmArrayInt.h>
// End local includes

class romArrayInt
{
public:
    romArrayInt(rfmDatabase& db)
        : m_Array(db.ArrayInt(1, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_ARRAY_INT", 8)))
    { };
    romArrayInt(rfmDatabase& db, rfmHandle handle)
        : m_Array(db.ArrayInt(handle, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_ARRAY_INT", 8)))
    { };

    inline rfmHandle Handle(void) const { return m_Array.Handle(); };
    inline int        Length(void) const { return m_Array.Length(); };
    inline int        Location(void) const { return m_Array.Location(); };
    inline void       Seek(int rowIndex) { m_Array.Seek(rowIndex); };
    inline int        Snap(void) { return m_Array.Snap(); };
    inline void       Flush(void) { m_Array.Flush(); };

    inline int  Read(int* data, int size = 1) { return m_Array.Read(data, size); };
    inline void Write(const int* data, int size = 1) { m_Array.Write(data, size); };
    inline void Truncate(int length) { m_Array.Truncate(length); }


private:
    rfmArrayInt m_Array;

    // These methods are being disabled.
    romArrayInt& operator= (const romArrayInt&);
    romArrayInt(const romArrayInt&);
};

#endif