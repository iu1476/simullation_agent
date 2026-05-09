#ifndef romArrayUint_h
#define romArrayUint_h

// Begin local includes
#include <clsExtQuant.h>
#include <rfmDatabase.h>
#include <rfmArrayInt.h>
// End local includes

class romArrayUint
{
public:
    romArrayUint(rfmDatabase& db)
        : m_Array(db.ArrayInt(1, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_ARRAY_UINT", 8)))
    { };
    romArrayUint(rfmDatabase& db, rfmHandle handle)
        : m_Array(db.ArrayInt(handle, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_ARRAY_UINT", 8)))
    { };

    inline rfmHandle Handle(void) const { return m_Array.Handle(); };
    inline int        Length(void) const { return m_Array.Length(); };
    inline int        Location(void) const { return m_Array.Location(); };
    inline void       Seek(int rowIndex) { m_Array.Seek(rowIndex); };
    inline int        Snap(void) { return m_Array.Snap(); };
    inline void       Flush(void) { m_Array.Flush(); };

    inline int  Read(unsigned int* data, int size = 1) { return m_Array.Read((int*)data, size); };
    inline void Write(const unsigned int* data, int size = 1) { m_Array.Write((int*)data, size); };
    inline void Truncate(int length) { m_Array.Truncate(length); }

private:
    rfmArrayInt m_Array;

    // These methods are being disabled.
    romArrayUint& operator= (const romArrayUint&);
    romArrayUint(const romArrayUint&);
};

#endif