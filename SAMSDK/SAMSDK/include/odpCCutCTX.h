#ifndef odpCCutCTX_h
#define odpCCutCTX_h

//
// Begin local includes
//
#include <odpCCommonCTX.h>
#include <fbdCEnums.h>
#include <g3dPoint.h>

//
// SECTION: Class definition for odpCCutCTX
//

class odpCCutCTX
{
public:
    // Constructors/destructor
    odpCCutCTX();
    odpCCutCTX(const odpCCutCTX&);
    ~odpCCutCTX();

    // Operators
    bool operator==(const odpCCutCTX&) const;
    bool operator!=(const odpCCutCTX&) const;
    const odpCCutCTX& operator=(const odpCCutCTX&);

    // These two methods are used to track whether the object has been used
    // to create a plot.
    void  SetAccessed() { accessed = true; }
    bool  Accessed() const { return  accessed; }

    // Get methods
    bool  UseBelowOptions() const { return  useBelowOptions; }
    bool  UseOnOptions() const { return  useOnOptions; }
    bool  UseAboveOptions() const { return  useAboveOptions; }

    const odpCCommonCTX& ConstBelowCTX() const { return  belowCTX; }
    const odpCCommonCTX& ConstOnCTX() const { return  onCTX; }
    const odpCCommonCTX& ConstAboveCTX() const { return  aboveCTX; }

    odpCCommonCTX& BelowCTX() { return  belowCTX; }
    odpCCommonCTX& OnCTX() { return  onCTX; }
    odpCCommonCTX& AboveCTX() { return  aboveCTX; }

    odpCFreeBodyCutThruEnm  FreeBodyCutThru() const { return freeBodyCutThru; }
    odpCFreeBodyStepThruEnm FreeBodyStepThru() const { return freeBodyStepThru; }
    uint NumCutFreeBody() const { return numCutFreeBody; }
    float CutFreeBodyMin() const { return cutFreeBodyMin; }
    float CutFreeBodyMax() const { return cutFreeBodyMax; }
    bool CutFreeBodyMinByUser() const { return cutFreeBodyMinByUser; }
    bool CutFreeBodyMaxByUser() const { return cutFreeBodyMaxByUser; }
    
    bool ShowHeatFlowRate() const { return showHeatFlowRate; }

    bool DisplaySlicing() const { return displaySlicing; }
    bool SlicingAtPathNodes() const { return slicingAtPathNodes; }

    bool SumOnPath() const { return sumOnPath; }
    fbdCSummationLocationEnm SummationLoc() const { return summationLoc; }
    const g3dPoint& SummationPoint() const { return summationPoint; }
    const g3dVector& YAxis() const { return yAxis; }

    fbdCComponentResolutionEnm  ComponentResolution() const { return componentResolution; }
    odpCCsysTypeEnm  CsysType() const { return csysType; }
    const QString& CsysName() const { return csysName; }
    const QString& PathName() const { return pathName; }

    // Set methods
    void  SetUseBelowOptions(bool val) { useBelowOptions = val; }
    void  SetUseOnOptions(bool val) { useOnOptions = val; }
    void  SetUseAboveOptions(bool val) { useAboveOptions = val; }

    void  SetBelowCTX(const odpCCommonCTX& value) { belowCTX = value; }
    void  SetOnCTX(const odpCCommonCTX& value) { onCTX = value; }
    void  SetAboveCTX(const odpCCommonCTX& value) { aboveCTX = value; }

    void SetFreeBodyCutThru(odpCFreeBodyCutThruEnm val) { freeBodyCutThru = val; }
    void SetShowHeatFlowRate(bool val) { showHeatFlowRate = val; }
    void SetSummationLoc(fbdCSummationLocationEnm val) { summationLoc = val; }
    void SetSummationPoint(const g3dPoint& val) { summationPoint = val; }
    void SetComponentResolution(fbdCComponentResolutionEnm val) { componentResolution = val; }
    void SetCsysName(odpCCsysTypeEnm typ, const QString& val = "")
    {
        csysType = typ; csysName = val;
    }

    uint  ModifyCount() const { return  modifyCount; }
    void  UpdateModifyCount() { modifyCount = odpCUtils::Instance().UpdateMaxObjectCount(); }

    bool DisplaySlicingCondition() const;

protected:
    bool  useBelowOptions; // 0
    bool  useOnOptions; // 1
    bool  useAboveOptions; // 2

    odpCCommonCTX  belowCTX; // 8
    odpCCommonCTX  onCTX; // 424
    odpCCommonCTX  aboveCTX; // 840

    // Free body diagram
    odpCFreeBodyCutThruEnm freeBodyCutThru; // 1256, 314
    odpCFreeBodyStepThruEnm freeBodyStepThru; // 1260, 315
    uint numCutFreeBody; // 1264, 316
    float cutFreeBodyMin; // 1268, 317
    float cutFreeBodyMax; // 1272, 318

    bool cutFreeBodyMinByUser; // 1276
    bool cutFreeBodyMaxByUser; // 1277

    bool showHeatFlowRate; // 1278
    
    bool displaySlicing; // 1279
    bool slicingAtPathNodes; // 1280

    bool sumOnPath; // 1281
    fbdCSummationLocationEnm summationLoc; // 1284, 321
    g3dPoint summationPoint; // 1288, 322; 1292, 323; 1296, 324; 1300, 325
    g3dVector yAxis; // 1304, 326; 1308, 327; 1312, 328
    fbdCComponentResolutionEnm componentResolution; // 1316, 329
    odpCCsysTypeEnm csysType; // 1320, 330
    QString csysName; // 1328, 166; 1336, 167
    QString pathName; // 1344, 168; 1352, 169

    // counters used for display lists
    uint modifyCount; // 1360, 340

private:
    bool  accessed; // 1364
};

#endif /* odpCCutCTX_h */