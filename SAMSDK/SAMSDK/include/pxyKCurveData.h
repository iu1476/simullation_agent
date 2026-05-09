/* -*- mode: c++ -*- */

#ifndef pxyKCurveData_h
#define pxyKCurveData_h

// Begin Local Includes

#include <SMAPltCurveData.h>
#include <pxyKEnums.h>
//#include <pxyKToolset.h>
#include <omiBlkBitVect.h>
#include <cowListFloat.h>

// Forward Decalarations

class pxyKUnit;
class SMAPltQuantityType;

// Class Definition

class pxyKCurveData : public SMAPltCurveData
{
    friend bool isXEqual(const pxyKCurveData &, const pxyKCurveData &);
    friend int isXMonotonic(const pxyKCurveData &);
    friend int computeNumPoints(const pxyKCurveData &, const pxyKCurveData &);

    /*
    friend pxyKCurveData *operator+(const pxyKCurveData &, float);
    friend pxyKCurveData *operator-(const pxyKCurveData &, float);
    friend pxyKCurveData *operator-(float, const pxyKCurveData &);
    friend pxyKCurveData *operator*(const pxyKCurveData &, float);
    friend pxyKCurveData *operator/(float, const pxyKCurveData &);
    friend pxyKCurveData *operator^(const pxyKCurveData &, float);
    friend pxyKCurveData *operator^(float, const pxyKCurveData &);

    friend pxyKCurveData *multiOper(pxyKCurveDataList &, const cowListFloat &, pxyKOperationEnum);
    friend pxyKCurveData *binaryOper(const pxyKCurveData &, const pxyKCurveData &, pxyKOperationEnum);
    friend pxyKCurveData *unaryOper(const pxyKCurveData &, pxyKOperationEnum, int);
    friend pxyKCurveData *smooth2Oper(const pxyKCurveData &, double);
    friend pxyKCurveData *fitOper(const pxyKCurveData &, int, pxyKFitEnum);
    friend pxyKCurveData *truncateOper(const pxyKCurveData &, double, double, int, double);
    friend pxyKCurveData *combineOper(const pxyKCurveData &, const pxyKCurveData &);
    friend pxyKCurveData *srssOper(pxyKCurveDataList &);
    friend pxyKCurveData *linearizeXy(const pxyKCurveData &, pxyKLinearizeCompEnum);

    friend void getOperateData(const pxyKCurveData &, pxyKCurveData *&, int, bool, double,
                               SMABasPlt_InterpolateEnum, float, float, bool);
    friend pxyKCurveData *iirFilter(const pxyKCurveData &, float, int, float, SMABasPlt_InterpolateEnum,
                                     float, float, SMABasPlt_EndConditionEnum, SMABasPlt_EndConditionEnum,
                                     SMABasPlt_OperationEnum, bool);
    friend pxyKCurveData *decimFilter(const pxyKCurveData &, int, int);
    friend pxyKCurveData *interp(const pxyKCurveData &, float, SMABasPlt_InterpolateEnum, float, float);
    friend pxyKCurveData *saeFilter(const pxyKCurveData &, double, SMABasPlt_InterpolateEnum,
                                     float, float, SMABasPlt_EndConditionEnum, SMABasPlt_EndConditionEnum, bool);
    friend pxyKCurveData *sbFilter(const pxyKCurveData &, double, int, SMABasPlt_InterpolateEnum,
                                    float, float, SMABasPlt_EndConditionEnum, SMABasPlt_EndConditionEnum, bool);
    friend pxyKCurveData *sbFilter_dep(const pxyKCurveData &, double, double, int);
    */
public:
    pxyKCurveData(const QString &name, int num);
    pxyKCurveData(const QString &name, float value);
    ~pxyKCurveData();

    const QString &curveDataName() const { return m_curveDataName; }
    void rename(const QString &name);

    // inline accessors
    /// Get Dataflags
    virtual int dataFlags()      const { return SMAPlt_2D;}

    int getNumPoints()           const { return m_numPoints; }
    // todo
    //const float *getAbscissa()   const { return m_abscissa; }
    //float *&abscissa()                  { return m_abscissa; }
    //float getAbscissa(int index) const { return m_abscissa[index]; }
    //const float *getOrdinate()   const { return m_ordinate; }
    //float *&ordinate()                  { return m_ordinate; }
    //float getOrdinate(int index) const { return m_ordinate[index]; }

    /// Set Legend Label
    void setLegendLabel(const QString &val)    { m_legendLabel = val; }
    virtual const QString &legendLabel() const { return m_legendLabel; }

    /* todo
    void allocLinkedData();
    void setNumPoints(int num);
    void setData(float *ord, float *abs, int num);
    void setDelta(int rsn, int row, float absc, float ord);
    void cullExtraPts(int extraPts);

    virtual bool abscissaRange(float &min,          ///< min abscissa value
                               float &max) const;   ///< max abscissa value
    virtual bool ordinateRange(float& min,          ///< min ordinate value
                               float& max) const;   ///< max ordinate value

    /// Get Number of Abscissa values
    virtual int numAbscissa() const;
    virtual int numOrdinate(int aId = 0) const;
    virtual float getAbsc(int id) const;
    virtual float getOrd(int id) const;
    void appendAbscOrd(float x, float y) { m_abscissa[m_curId] = x; m_ordinate[m_curId++] = y; }
    void appendAbscOrdDupCheck(float x, float y);
    void appendTmpAbscOrd(float x, float y) { m_tmpAbs.Append(x); m_tmpOrd.Append(y); }
    void appendTmpAbscOrdDupCheck(float x, float y);
    void setLinkedData(int id, float x) { m_linkedData[id] = x; }

    /// Get Abscissa Unit
    virtual const SMAPltQuantityType* constAbscissaUnit() const;

    /// Get Abscissa Unit
    virtual SMAPltQuantityType* abscissaUnit();
    /// Set Abscissa Unit
    virtual void setAbscissaUnit(SMAPltQuantityType* unit);
    
    /// Get Ordinate Unit
    virtual const SMAPltQuantityType* constOrdinateUnit() const;
    /// Get Ordinate Unit
    virtual SMAPltQuantityType* ordinateUnit();
    /// Set Ordinate Unit
    virtual void setOrdinateUnit(SMAPltQuantityType* unit);
    
    /// Get Linked Unit
    virtual const SMAPltQuantityType* constLinkedUnit() const;
    /// Get Linked Unit
    virtual SMAPltQuantityType* linkedUnit();
    /// Set Linked Unit
    virtual void setLinkedUnit(SMAPltQuantityType* unit);

    int computeAnimIndex(float animVal) const;

    void begin() { m_curId = 0; m_begin = true; }
    void end();
    
    void copyData(const pxyKCurveData &);
    void copyDuplicates(const pxyKCurveData &);
    void copyDuplicates(const pxyKCurveData &, const pxyKCurveData &);
    void copyStrings(const pxyKCurveData &, const char *tag = 0);
    void copyStrings(const pxyKCurveData &, const pxyKCurveData &, const char *tag = 0);

    void setSourceType(pxyKSourceEnum val)
        {m_sourceType = val;}
    void setSourceFileName(const QString &val) { m_sourceFileName = val; }
    void setSourceDescription(const QString &val) { m_sourceDescription = val; }
    void setContentDescription(const QString &val) { m_contentDescription = val; }
    void setPositionDescription(const QString &val) { m_positionDescription = val; }
    void setXAxisLabel(const QString &val) { m_xAxisLabel = val; }
    void setYAxisLabel(const QString &val) { m_yAxisLabel = val; }

    // use only for copying user xy data to session xy data
    void setScalar(float val) { m_isScalar = true; m_scalar = val; }

    pxyKSourceEnum   sourceType() const { return m_sourceType; }

    const QString &sourceFileName()      const { return m_sourceFileName; }
    const QString &sourceDescription()   const { return m_sourceDescription; }
    const QString &contentDescription()  const { return m_contentDescription; }
    const QString &positionDescription() const { return m_positionDescription; }
    const QString &xAxisLabel()          const { return m_xAxisLabel; }
    const QString &yAxisLabel()          const { return m_yAxisLabel; }

    bool  isScalar() const { return m_isScalar; }
    float scalar()   const { return m_scalar; }

    bool hasDuplicates() const { return (m_dupLoc.BitCount() > 0); }
    bool isDuplicate(int id) const { return m_dupLoc.GetBit(id); }
    const omiBlkBitVect &getDuplicates() const { return m_dupLoc; }
    void setDuplicateLoc(int val) { m_dupLoc.SetBit(val); }
    //bool isTemp() const { return m_curveDataName.Empty() || m_curveDataName[0] == '_'; }

    QString description(bool forSummary) const;

    /// Is instance being deleted ?
    bool beingDeleted() { return m_bBeingDeleted; }

    // Operations
    pxyKCurveData *slice(int lo, int hi) const;
    pxyKCurveData *diff() const;
    pxyKCurveData *intg() const;

    void append(const pxyKCurveDataList &);
    
    omuPrimitive *GetDataAsPrim() const;
    */
protected:
    QString m_legendLabel;

private:
    pxyKCurveData();
    pxyKCurveData(const pxyKCurveData &);
    bool operator==(const pxyKCurveData &) const;
    bool operator!=(const pxyKCurveData &) const;
    pxyKCurveData &operator=(const pxyKCurveData &);

    void cleanup();

    QString m_curveDataName; // 0 
    int m_curId, m_numPoints; //
    bool m_begin;//

    float *m_ordinate, *m_abscissa; //存储 Y/X轴数据点的数组
    //float *m_linkedData;
    //omiBlkBitVect m_dupLoc;

    cowListFloat m_tmpAbs, m_tmpOrd;
    // todo
    //pxyKUnit* m_pAbsUnit;
    //pxyKUnit* m_pOrdUnit;
    //pxyKUnit* m_pLinkedUnit;

    pxyKSourceEnum   m_sourceType;
    QString        m_sourceFileName;
    QString        m_sourceDescription;
    QString        m_contentDescription;
    QString        m_positionDescription;
    QString        m_xAxisLabel;
    QString        m_yAxisLabel;
    bool              m_isScalar;
    float             m_scalar; 

    bool m_bBeingDeleted; ///< Set if instance is being deleted 
};

#endif
