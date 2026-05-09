#ifndef korCOutputKey_h
#define korCOutputKey_h

// Begin local includes

const int ibitperintx = 32;

////////////////////////////////////////////////////
//     korCOutputKey
////////////////////////////////////////////////////

class korCOutputKey
{
protected:
    korCOutputKey(const int size, int* vals) :
        m_numvals(size), m_pval(vals)
    {
        for (int i = 0; i < m_numvals; m_pval[i++] = 0);
    }

public:

    virtual ~korCOutputKey() {};

    inline void Set(const int& ival);
    inline bool IsSet(const int& ival) const;

    void SetMulti(const int* pval)
    {
        int k = 0;
        while (pval[k]) Set(pval[k++]);
    }

    void And(const korCOutputKey& rhs) const;
    void Or(const korCOutputKey& rhs) const;
    void Xor(const korCOutputKey& rhs) const;
    bool operator==(const korCOutputKey& rhs) const;
    bool operator!=(const korCOutputKey& rhs) const
    {
        return !(*this == rhs);
    }
    void operator=(const korCOutputKey& rhs)
    {
        SetMembers(rhs);
    }

    operator bool() const { return !IsNull(); }

    inline bool IsNull() const;

    void SetMembers(const korCOutputKey& master)
    {
        for (int i = 0; i < m_numvals; i++) m_pval[i] = master.m_pval[i];
    }

    void SetMembers(const int* pval)
    {
        for (int i = 0; i < m_numvals; i++) m_pval[i] = pval[i];
    }

    void SetAll()
    {
        for (int i = 0; i < m_numvals; i++) m_pval[i] = 0xffffffff;
    }
    void UnsetAll()
    {
        for (int i = 0; i < m_numvals; i++) m_pval[i] = 0x0;
    }

    int FirstBit() const;

protected:
    int* m_pval;
    int m_numvals;

private:
    int Bit(int ival) const { return (ival - 1) % ibitperintx; }
    int Index(int ival) const { return (ival - 1) / ibitperintx; }

    korCOutputKey() {};
    korCOutputKey(const korCOutputKey& key) {};

};

inline void korCOutputKey::Set(const int& ival)
{
    if (ival <= 0) return;
    m_pval[Index(ival)] |= (1 << Bit(ival));
}

inline bool korCOutputKey::IsSet(const int& ival) const
{
    if (ival <= 0) return false;
    return m_pval[Index(ival)] & (1 << Bit(ival));
}

inline bool korCOutputKey::IsNull() const
{
    for (int i = 0; i < m_numvals; i++)
        if (m_pval[i]) return false;
    return true;
}

#endif // !defined(AFX_KORC_OUTPUTKEY_H_)