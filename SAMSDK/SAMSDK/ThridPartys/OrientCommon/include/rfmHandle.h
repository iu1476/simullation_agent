#ifndef rfmHandle_h
#define rfmHandle_h

// Begin local includes
// End local includes

#define RFM_NULL_HANDLE rfmHandle()

class rfmIO;

class rfmHandle
{
public:
    inline rfmHandle() : m_NextRowIndex(0) { };

    inline int operator== (rfmHandle r) const
    {
        return m_NextRowIndex == r.m_NextRowIndex;
    }

    inline int operator!= (rfmHandle r) const
    {
        return m_NextRowIndex != r.m_NextRowIndex;
    }

    inline int Reference(void) const { return m_NextRowIndex; };

private:
    inline rfmHandle(int ref) : m_NextRowIndex(ref) { };

    friend class rfmHandleConverter;
    friend class rfmDatabaseReprFile;
    friend class rfmSpaceReprFile;
    friend class rfmTaggedStream;
    friend class rfmPyHandle;
    friend class rfmRowImpl;

    // Data members
    int m_NextRowIndex;
};

#endif