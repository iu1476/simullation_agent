#ifndef odpCFreeBodyCTX_h
#define odpCFreeBodyCTX_h

//
// Begin local includes
#include <odpCEnums.h> 
#include <odpCUtils.h>
#include <sesCCanvasEnums.h>

//
// SECTION: Class definition for odpCFreeBodyCTX
//

class odpCFreeBodyCTX
{
public:
    // Constructors/destructor
    odpCFreeBodyCTX();
    odpCFreeBodyCTX(const odpCFreeBodyCTX&);
    ~odpCFreeBodyCTX();

    // Operators
    bool operator==(const odpCFreeBodyCTX&) const;
    bool operator!=(const odpCFreeBodyCTX&) const;
    const odpCFreeBodyCTX& operator=(const odpCFreeBodyCTX&);

    // Get methods
    odpCFreeBodyScaleModeEnm ScaleModeF() const { return scaleModeF; }
    odpCFreeBodyScaleModeEnm ScaleModeM() const { return scaleModeM; }
    float SizePercentageF() const { return sizePercentageF; }
    float SizePercentageM() const { return sizePercentageM; }
    bool DrawLabelF() const { return drawLabelF; }
    bool DrawLabelM() const { return drawLabelM; }
    float ThresholdF() const { return thresholdF; }
    float ThresholdM() const { return thresholdM; }
    bool ShowComp1F() const { return showComp1F; }
    bool ShowComp1M() const { return showComp1M; }
    bool ShowComp2F() const { return showComp2F; }
    bool ShowComp2M() const { return showComp2M; }
    bool ShowComp3F() const { return showComp3F; }
    bool ShowComp3M() const { return showComp3M; }
    const QString& ResultantColorF() const { return resultantColorF; }
    const QString& ResultantColorM() const { return resultantColorM; }
    const QString& Comp1ColorF() const { return comp1ColorF; }
    const QString& Comp1ColorM() const { return comp1ColorM; }
    const QString& Comp2ColorF() const { return comp2ColorF; }
    const QString& Comp2ColorM() const { return comp2ColorM; }
    const QString& Comp3ColorF() const { return comp3ColorF; }
    const QString& Comp3ColorM() const { return comp3ColorM; }
    const QString& TextColorF() const { return textColorF; }
    const QString& TextColorM() const { return textColorM; }
    const QString& TextFontF() const { return textFontF; }
    const QString& TextFontM() const { return textFontM; }
    int NumDigitsF() const { return numDigitsF; }
    int NumDigitsM() const { return numDigitsM; }
    sesCLegendNumberFormatEnm NumberFormatF() const { return numberFormatF; }
    sesCLegendNumberFormatEnm NumberFormatM() const { return numberFormatM; }
    bool ShowForce() const { return showForce; }
    bool ShowMoment() const { return showMoment; }
    bool ConstantLength() const { return constantLength; }
    odpCVectorDisplayQuantityEnm VectorDisplay() const { return vectorDisplay; }

    // Set methods
    void SetScaleModeF(odpCFreeBodyScaleModeEnm mode) { scaleModeF = mode; }
    void SetScaleModeM(odpCFreeBodyScaleModeEnm mode) { scaleModeM = mode; }
    void SetSizePercentageF(float val) { sizePercentageF = val; }
    void SetSizePercentageM(float val) { sizePercentageM = val; }
    void SetDrawLabelF(bool val) { drawLabelF = val; }
    void SetDrawLabelM(bool val) { drawLabelM = val; }
    void SetThresholdF(float val) { thresholdF = val; }
    void SetThresholdM(float val) { thresholdM = val; }
    void SetShowComp1F(bool val) { showComp1F = val; }
    void SetShowComp1M(bool val) { showComp1M = val; }
    void SetShowComp2F(bool val) { showComp2F = val; }
    void SetShowComp2M(bool val) { showComp2M = val; }
    void SetShowComp3F(bool val) { showComp3F = val; }
    void SetShowComp3M(bool val) { showComp3M = val; }
    void SetResultantColorF(const QString& val) { resultantColorF = val; }
    void SetResultantColorM(const QString& val) { resultantColorM = val; }
    void SetComp1ColorF(const QString& val) { comp1ColorF = val; }
    void SetComp1ColorM(const QString& val) { comp1ColorM = val; }
    void SetComp2ColorF(const QString& val) { comp2ColorF = val; }
    void SetComp2ColorM(const QString& val) { comp2ColorM = val; }
    void SetComp3ColorF(const QString& val) { comp3ColorF = val; }
    void SetComp3ColorM(const QString& val) { comp3ColorM = val; }
    void SetTextColorF(const QString& val) { textColorF = val; }
    void SetTextColorM(const QString& val) { textColorM = val; }
    void SetTextFontF(const QString& val) { textFontF = val; }
    void SetTextFontM(const QString& val) { textFontM = val; }
    void SetNumDigitsF(int val) { numDigitsF = val; }
    void SetNumDigitsM(int val) { numDigitsM = val; }
    void SetNumberFormatF(sesCLegendNumberFormatEnm val) { numberFormatF = val; }
    void SetNumberFormatM(sesCLegendNumberFormatEnm val) { numberFormatM = val; }
    void SetShowForce(bool val) { showForce = val; }
    void SetShowMoment(bool val) { showMoment = val; }
    void SetConstantLength(bool val) { constantLength = val; }
    void SetVectorDisplay(odpCVectorDisplayQuantityEnm e) {
        vectorDisplay = e;
    }

    uint  ModifyCount() const { return  modifyCount; }
    void  UpdateModifyCount() { modifyCount = odpCUtils::Instance().UpdateMaxObjectCount(); }

protected:
    odpCFreeBodyScaleModeEnm scaleModeF, scaleModeM;
    float sizePercentageF, sizePercentageM;
    bool  drawLabelF, drawLabelM;
    float thresholdF, thresholdM;
    bool  showComp1F, showComp1M;
    bool  showComp2F, showComp2M;
    bool  showComp3F, showComp3M;
    QString resultantColorF, resultantColorM;
    QString comp1ColorF, comp1ColorM;
    QString comp2ColorF, comp2ColorM;
    QString comp3ColorF, comp3ColorM;
    QString textColorF, textColorM;
    QString textFontF, textFontM;
    int numDigitsF, numDigitsM;
    sesCLegendNumberFormatEnm  numberFormatF, numberFormatM;
    bool  showForce;
    bool  showMoment;
    bool  constantLength;
    odpCVectorDisplayQuantityEnm vectorDisplay; //resultant,component
    uint modifyCount;
};

#endif /* odpCFreeBodyCTX_h */