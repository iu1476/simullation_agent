#ifndef odbEnumMap_h
#define odbEnumMap_h

// Begin local includes
#include <bdoTypes.h>
#include <ptoCBeamOrientation.h>
#include <ptoCMaterialOrientation.h>
#include <resInvariant.h>
#include <dtuDatumEnums.h>
#include <odbEnum.h>
#include <uddEnums.h>
#include <annCEnums.h>

// End local includes
// Forward declarations
class shpShape;


odbEnum::odbDataTypeEnum mapTypeEnum(resDataTypeEnm res);
resDataTypeEnm unMapTypeEnum(odbEnum::odbDataTypeEnum res);

odbEnum::odbResultPositionEnum mapOutputLocEnum(resOutputPositionEnm res);
resOutputPositionEnm unMapOutputLocEnum(odbEnum::odbResultPositionEnum res);

odbEnum::odbInvariantEnum mapInvarEnum(resInvariantEnm res);
resInvariantEnm unMapInvarEnum(odbEnum::odbInvariantEnum res);

unsigned int unMapAxisEnum(odbEnum::odbAxisEnum axis);
ptoCMaterialOrientation::axisEnm unMapAxisEnumToOrientationAxis(odbEnum::odbAxisEnum axis);
odbEnum::odbAxisEnum mapAxisEnumToOrientationAxis(ptoCMaterialOrientation::axisEnm axis);

unsigned int unMapStackDirectionEnum(odbEnum::odbStackDirectionEnum stack);
ptoCMaterialOrientation::stackDirectionEnm unMapStackDirectionEnumToStackDirection(odbEnum::odbStackDirectionEnum stack);
odbEnum::odbStackDirectionEnum mapStackDirectionEnumToStackDirection(ptoCMaterialOrientation::stackDirectionEnm stack);

odbEnum::odbOrientationMethodEnum mapOrientationMethodEnum(ptoCBeamOrientation::methodEnm method);
ptoCBeamOrientation::methodEnm unMapOrientationMethodEnum(odbEnum::odbOrientationMethodEnum method);

dtuDatumCsysType unMapDatumCsysType(odbEnum::odbDatumCsysTypeEnum);

odbEnum::odbXYSourceTypeEnm mapSourceTypeEnum( uddXYSourceTypeEnm udd);
uddXYSourceTypeEnm unMapSourceTypeEnum(odbEnum::odbXYSourceTypeEnm odb);
typedef uddxySourceTypeEnumConst odbxySourceTypeEnumConst;

odbEnum::odbPartTypeEnum mapPartTypeEnum(bdoAnalysis type);

odbEnum::odbDimensionEnum mapDimensionEnum(bdoSpace space);

odbEnum::odbRelativePositionEnm mapRelativePositionEnum(annCRelativePositionEnm  res);

odbEnum::odbArrowHeadStyleEnm mapArrowHeadStyleEnm(annCArrowHeadStyleEnm  res);

odbEnum::odbLineStyleEnm mapLineStyleEnm(annCLineStyleEnm   res);

odbEnum::odbLineThicknessEnm mapLineThicknessEnm(annCLineThicknessEnm  res);

odbEnum::odbBackgroundStyleEnm mapBackgroundStyleEnm(annCBackgroundStyleEnm  res);

odbEnum::odbLineJustificationEnm mapLineJustificationEnm(annCJustificationEnm  res);

odbEnum::odbElementFaceEnum mapElementFaceEnum(int faceId,
                                                 const shpShape *shape);
odbEnum::odbElementFaceEnum mapElementFaceEnum(int  faceId,
                                                 bool shell, bool edge);
int unMapElementFaceEnum(odbEnum::odbElementFaceEnum face);

annCRelativePositionEnm unMapRelativePositionEnm(odbEnum::odbRelativePositionEnm  res);

annCArrowHeadStyleEnm unMapArrowHeadStyleEnm(odbEnum::odbArrowHeadStyleEnm  res);

annCLineStyleEnm unMapLineStyleEnm(odbEnum::odbLineStyleEnm  res);

annCLineThicknessEnm unMapLineThicknessEnm(odbEnum::odbLineThicknessEnm  res);

annCBackgroundStyleEnm unMapBackgroundStyleEnm(odbEnum::odbBackgroundStyleEnm  res);

annCJustificationEnm unMapLineJustificationEnm(odbEnum::odbLineJustificationEnm  res);

odbEnum::odbDimensionEnum mapPartSpaceEnm(bdoSpace space);

#endif // odbEnumMap_h
