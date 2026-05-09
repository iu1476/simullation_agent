#ifndef romArrayFloat_h
#define romArrayFloat_h

// Begin local includes
#include <clsExtQuant.h>
#include <rfmDatabase.h>
#include <rfmArrayFloat.h>
// End local includes

class romArrayFloat
{
public:
    romArrayFloat(rfmDatabase& db)
        : m_Array(db.ArrayFloat(1, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_ARRAY_FLOAT", 8)))
    { };
    romArrayFloat(rfmDatabase& db, rfmHandle handle)
        : m_Array(db.ArrayFloat(handle, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_ARRAY_FLOAT", 8)))
    { };

    inline rfmHandle Handle(void) const { return m_Array.Handle(); };
    inline int        Length(void) const { return m_Array.Length(); };
    inline int        Location(void) const { return m_Array.Location(); };
    inline void       Seek(int rowIndex) { m_Array.Seek(rowIndex); };
    inline int        Snap(void) { return m_Array.Snap(); };
    inline void       Flush(void) { m_Array.Flush(); };

    inline int  Read(float* data, int size = 1) { return m_Array.Read(data, size); };
    inline void Write(const float* data, int size = 1) { m_Array.Write(data, size); };
    inline void Truncate(int length) { m_Array.Truncate(length); }

private:
    rfmArrayFloat m_Array;

    // These methods are being disabled.
    romArrayFloat& operator= (const romArrayFloat&);
    romArrayFloat(const romArrayFloat&);
};

#endif