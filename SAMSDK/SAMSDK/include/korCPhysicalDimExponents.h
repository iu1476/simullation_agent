/*   -*- mode: c++ -*-   */
#ifndef korCPhysicalDimExponents_h
#define korCPhysicalDimExponents_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korCPhysicalDimExponents.h
// 
// Description:  Class used to get the variable dimension.
//

// Includes

// Begin local includes
// Forward declarations
class QString;


enum korCExponentBase
{
    korC_One,
    korC_Half,             //squareRoot
    korC_Third,            //cubicRoot
    korC_Quarter           //quadraticRoot
};

// Class definition
class korCPhysicalDimExponents
{
public:
    korCPhysicalDimExponents(unsigned int u1 = 0, unsigned int u2 = 0) :
        m_uFirst(u1), m_uSecond(u2)
    {}
    korCPhysicalDimExponents(const korCPhysicalDimExponents& src) :
        m_uFirst(src.m_uFirst), m_uSecond(src.m_uSecond)
    {}

    korCPhysicalDimExponents(int timeExp, korCExponentBase timeBase,
        int length, korCExponentBase lengthBase,
        int mass, korCExponentBase massBase,
        int angle, korCExponentBase angleBase,
        int temperature, korCExponentBase tempBase,
        int eCurrent, korCExponentBase eCurrentBase,
        int substance, korCExponentBase substanceBase,
        int lumIntens, korCExponentBase lumIntensBase
    );
    void setTimeExponent(int exp, korCExponentBase expBase = korC_One)
    {
        m_uFirst = exp ? (m_uFirst & (~korC_TimeExpMask) |
            ((exp + korC_ZeroShift) | expBase << korC_BaseShift) <<
            korC_TimeShift) : m_uFirst & (~korC_TimeExpMask);
    }
    int getTimeExponent(korCExponentBase& expBase) const
    {
        int nExp = (m_uFirst & korC_TimeExpMask) >> korC_TimeShift;
        expBase = (korCExponentBase)(nExp >> korC_BaseShift);

        return (nExp ? ((nExp & korC_BaseMask) - korC_ZeroShift) : 0);
    }

    void setLengthExponent(int exp, korCExponentBase expBase = korC_One)
    {
        m_uFirst = exp ? (m_uFirst & (~korC_LengthExpMask) |
            ((exp + korC_ZeroShift) | expBase << korC_BaseShift) <<
            korC_LengthShift) : m_uFirst & (~korC_LengthExpMask);
    }
    int getLengthExponent(korCExponentBase& expBase) const
    {
        int nExp = (m_uFirst & korC_LengthExpMask) >> korC_LengthShift;
        expBase = (korCExponentBase)(nExp >> korC_BaseShift);

        return (nExp ? ((nExp & korC_BaseMask) - korC_ZeroShift) : 0);
    }

    void setMassExponent(int exp, korCExponentBase expBase = korC_One)
    {
        m_uFirst = exp ? (m_uFirst & (~korC_MassExpMask) |
            ((exp + korC_ZeroShift) | expBase << korC_BaseShift) <<
            korC_MassShift) : m_uFirst & (~korC_MassExpMask);
    }
    int getMassExponent(korCExponentBase& expBase) const
    {
        int nExp = (m_uFirst & korC_MassExpMask) >> korC_MassShift;
        expBase = (korCExponentBase)(nExp >> korC_BaseShift);

        return (nExp ? ((nExp & korC_BaseMask) - korC_ZeroShift) : 0);
    }

    void setAngleExponent(int exp, korCExponentBase expBase = korC_One)
    {
        m_uFirst = exp ? (m_uFirst & (~korC_AngleExpMask) |
            ((exp + korC_ZeroShift) | expBase << korC_BaseShift) <<
            korC_AngleShift) : m_uFirst & (~korC_AngleExpMask);
    }
    int getAngleExponent(korCExponentBase& expBase) const
    {
        int nExp = (m_uFirst & korC_AngleExpMask) >> korC_AngleShift;
        expBase = (korCExponentBase)(nExp >> korC_BaseShift);

        return (nExp ? ((nExp & korC_BaseMask) - korC_ZeroShift) : 0);
    }

    void setTemperatureExponent(int exp, korCExponentBase expBase = korC_One)
    {
        m_uSecond = exp ? (m_uSecond & (~korC_TempExpMask) |
            ((exp + korC_ZeroShift) | expBase << korC_BaseShift) <<
            korC_TempShift) : m_uSecond & (~korC_TempExpMask);
    }
    int getTemperatureExponent(korCExponentBase& expBase) const
    {
        int nExp = (m_uSecond & korC_TempExpMask) >> korC_TempShift;
        expBase = (korCExponentBase)(nExp >> korC_BaseShift);

        return (nExp ? ((nExp & korC_BaseMask) - korC_ZeroShift) : 0);
    }

    void setECurrentExponent(int exp, korCExponentBase expBase = korC_One)
    {
        m_uSecond = exp ? (m_uSecond & (~korC_ECurrentExpMask) |
            ((exp + korC_ZeroShift) | expBase << korC_BaseShift) <<
            korC_ECurrentShift) : m_uSecond & (~korC_ECurrentExpMask);
    }
    int getECurrentExponent(korCExponentBase& expBase) const
    {
        int nExp = (m_uSecond & korC_ECurrentExpMask) >> korC_ECurrentShift;
        expBase = (korCExponentBase)(nExp >> korC_BaseShift);

        return (nExp ? ((nExp & korC_BaseMask) - korC_ZeroShift) : 0);
    }

    void setSubstanceExponent(int exp, korCExponentBase expBase = korC_One)
    {
        m_uSecond = exp ? (m_uSecond & (~korC_SubstanceExpMask) |
            ((exp + korC_ZeroShift) | expBase << korC_BaseShift) <<
            korC_SubstanceShift) : m_uSecond & (~korC_SubstanceExpMask);
    }
    int getSubstanceExponent(korCExponentBase& expBase) const
    {
        int nExp = (m_uSecond & korC_SubstanceExpMask) >> korC_SubstanceShift;
        expBase = (korCExponentBase)(nExp >> korC_BaseShift);

        return (nExp ? ((nExp & korC_BaseMask) - korC_ZeroShift) : 0);
    }

    void setLuminExponent(int exp, korCExponentBase expBase = korC_One)
    {
        m_uSecond = exp ? (m_uSecond & (~korC_LuminExpMask) |
            ((exp + korC_ZeroShift) | expBase << korC_BaseShift) <<
            korC_LuminShift) : m_uSecond & (~korC_LuminExpMask);
    }
    int getLuminExponent(korCExponentBase& expBase) const
    {
        int nExp = (m_uSecond & korC_LuminExpMask) >> korC_LuminShift;
        expBase = (korCExponentBase)(nExp >> korC_BaseShift);

        return (nExp ? ((nExp & korC_BaseMask) - korC_ZeroShift) : 0);
    }

    void setToUnknown()
    {
        m_uFirst = 0xFFFFFFFF;
        m_uSecond = 0xFFFFFFFF;
    }
    bool isUnknown() const
    {
        return (m_uFirst == 0xFFFFFFFF && m_uSecond == 0xFFFFFFFF);
    }
    void setToNumber()
    {
        m_uFirst = 0xFFFFFFFF;
        m_uSecond = 0xEFFFFFFF;
    }
    bool isNumber() const
    {
        return (m_uFirst == 0xFFFFFFFF && m_uSecond == 0xEFFFFFFF);
    }

    korCPhysicalDimExponents sqrt() const;
    korCPhysicalDimExponents pow(float val) const;
    korCPhysicalDimExponents& operator= (const korCPhysicalDimExponents& src);
    bool operator== (const korCPhysicalDimExponents& src) const;
    korCPhysicalDimExponents operator/ (const korCPhysicalDimExponents& exps) const;
    korCPhysicalDimExponents operator* (const korCPhysicalDimExponents& exps) const;
    bool isSimilar(const korCPhysicalDimExponents& exps) const
    {
        return ((m_uFirst == exps.m_uFirst) & (m_uSecond == exps.m_uSecond));
    }

    ~korCPhysicalDimExponents() {};

    QString BuildQualifier() const;


private:
    bool addExponents(int& exp1, korCExponentBase& base1,
        int exp2, korCExponentBase base2) const;
    bool sqrtExponents(int& exp1, korCExponentBase& base1) const;
    bool powExponents(int& exp1, korCExponentBase& base1,
        int exp2, korCExponentBase base2) const;

    unsigned int m_uFirst;  // time, length, mass & angle exponents
    unsigned int m_uSecond; // temperature, electric current, amount of substance and luminous intensity 


    static const unsigned int korC_ZeroShift;
    static int korC_MaxExponent;
    static const unsigned int korC_TimeExpMask;
    static const unsigned int korC_TimeShift;
    static const unsigned int korC_LengthExpMask;
    static const unsigned int korC_LengthShift;
    static const unsigned int korC_MassExpMask;
    static const unsigned int korC_MassShift;
    static const unsigned int korC_AngleExpMask;
    static const unsigned int korC_AngleShift;
    static const unsigned int korC_TempExpMask;
    static const unsigned int korC_TempShift;
    static const unsigned int korC_ECurrentExpMask;
    static const unsigned int korC_ECurrentShift;
    static const unsigned int korC_SubstanceExpMask;
    static const unsigned int korC_SubstanceShift;
    static const unsigned int korC_LuminExpMask;
    static const unsigned int korC_LuminShift;

    static const unsigned int korC_BaseShift;
    static const unsigned int korC_BaseMask;
};

#endif /* korCPhysicalDimExponents_h */