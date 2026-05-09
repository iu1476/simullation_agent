#ifndef romArrayDouble_h
#define romArrayDouble_h

// Begin local includes
#include <clsExtQuant.h>
#include <rfmDatabase.h>
#include <rfmArrayDouble.h>
// End local includes

class romArrayDouble
{
public:
    romArrayDouble(rfmDatabase& db)
        : m_Array(db.ArrayDouble(1, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_ARRAY_DOUBLE", 8)))
    { };
    romArrayDouble(rfmDatabase& db, rfmHandle handle)
        : m_Array(db.ArrayDouble(handle, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_ARRAY_DOUBLE", 8)))
    { };

    inline rfmHandle Handle(void) const { return m_Array.Handle(); };
    inline int        Length(void) const { return m_Array.Length(); };
    inline int        Location(void) const { return m_Array.Location(); };
    inline void       Seek(int rowIndex) { m_Array.Seek(rowIndex); };
    inline int        Snap(void) { return m_Array.Snap(); };
    inline void       Flush(void) { m_Array.Flush(); };

    inline int  Read(double* data, int size = 1) { return m_Array.Read(data, size); };
    inline void Write(const double* data, int size = 1) { m_Array.Write(data, size); };
    inline void Truncate(int length) { m_Array.Truncate(length); }

private:
    rfmArrayDouble m_Array;

    // These methods are being disabled.
    romArrayDouble& operator= (const romArrayDouble&);
    romArrayDouble(const romArrayDouble&);
};

#endif