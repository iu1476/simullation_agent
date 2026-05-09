/****************************************************************************
**
** Qtitan Library by Developer Machines (FastInfoset component for Qt.C++)
** 
** Copyright (c) 2009-2022 Developer Machines (http://www.devmachines.com)
**           ALL RIGHTS RESERVED
** 
**  The entire contents of this file is protected by copyright law and
**  international treaties. Unauthorized reproduction, reverse-engineering
**  and distribution of all or any portion of the code contained in this
**  file is strictly prohibited and may result in severe civil and 
**  criminal penalties and will be prosecuted to the maximum extent 
**  possible under the law.
**
**  RESTRICTIONS
**
**  THE SOURCE CODE CONTAINED WITHIN THIS FILE AND ALL RELATED
**  FILES OR ANY PORTION OF ITS CONTENTS SHALL AT NO TIME BE
**  COPIED, TRANSFERRED, SOLD, DISTRIBUTED, OR OTHERWISE MADE
**  AVAILABLE TO OTHER INDIVIDUALS WITHOUT WRITTEN CONSENT
**  AND PERMISSION FROM DEVELOPER MACHINES
**
**  CONSULT THE END USER LICENSE AGREEMENT FOR INFORMATION ON
**  ADDITIONAL RESTRICTIONS.
**
****************************************************************************/

#ifndef QTN_FASTINFOSET_CONSTS_H
#define QTN_FASTINFOSET_CONSTS_H

#include "QtnFastInfosetDef.h"

QTITAN_BEGIN_NAMESPACE

extern const int FastInfosetInvalidHashEntryConst;
extern const int FastInfosetHashDefaultCapacityConst;
extern const int FastInfosetHashMaxCapacityConst;
extern const float FastInfosetHashDefaultLoadFactorConst;
extern const int FastInfosetValueVectorDefaultCapacityConst;
extern const int FastInfosetValueVectorMaxCapacityConst;
extern const QString FastInfoseXMLNamespacePrefixConst;
extern const int FastInfoseXMLNamespacePrefixLengthConst;
extern const QString FastInfoseXMLNamespaceNameConst;
extern const int FastInfoseXMLNamespaceNameLengthConst;
extern const QString FastInfoseXMLNSNamespacePrefixConst;
extern const int FastInfoseXMLNSNamespacePrefixLengthConst;
extern const QString FastInfoseXMLNSNamespaceNameConst;
extern const int FastInfoseXMLNSNamespaceNameLengthConst;
extern const int FastInfosetDocumentAdditionalDataFlagConst;
extern const int FastInfosetDocumentInitialVocabularyFlagConst;
extern const int FastInfosetDocumentNotationsFlagConst;
extern const int FastInfosetDocumentUnparsedEntitiesFlagConst;
extern const int FastInfosetDocumentCharacterEncodingSchemeConst;
extern const int FastInfosetDocumentStandaloneFlagConst;
extern const int FastInfosetDocumentVersionFlagConst;
extern const int FastInfosetInitialVocabularyExternalVocabularyFlagConst;
extern const int FastInfosetInitialVocabularyRestrictedAlphabetsFlagConst;
extern const int FastInfosetInitialVocabularyEncodingAlgorithmsFlagConst;
extern const int FastInfosetInitialVocabularyPrefixesFlagConst;
extern const int FastInfosetInitialVocabularyNamespaceNamesFlagConst;
extern const int FastInfosetInitialVocabularyLocalNamesFlagConst;
extern const int FastInfosetInitialVocabularyOtherNCNamesFlagConst;
extern const int FastInfosetInitialVocabularyOtherUrisFlagConst;
extern const int FastInfosetInitialVocabularyAttributeValuesFlagConst;
extern const int FastInfosetInitialVocabularyContentCharacterChunksFlagConst;
extern const int FastInfosetInitialVocabularyOtherStringsFlagConst;
extern const int FastInfosetInitialVocabularyElementNameSurrogatesFlagConst;
extern const int FastInfosetInitialVocabularyAttributeNameSurrogatesFlagConst;
extern const int FastInfosetNameSurrogatePrefixFlagConst;
extern const int FastInfosetNameSurrogateNameFlagConst;
extern const int FastInfosetNotationsConst;
extern const int FastInfosetNotationsMaskConst;
extern const int FastInfosetNotationsSystemIdentifierFlagConst;
extern const int FastInfosetNotationsPublicIdentifierFlagConst;
extern const int FastInfosetUnparsedEntitiesConst;
extern const int FastInfosetUnparsedEntitiesMaskConst;
extern const int FastInfosetUnparsedEntitiesPublicIdentifierFlagConst;
extern const int FastInfosetProcessingInstructionConst;
extern const int FastInfosetProcessingInstructionMaskConst;
extern const int FastInfosetCommentConst;
extern const int FastInfosetCommentMaskConst;    
extern const int FastInfosetDocumentTypeDeclConst;
extern const int FastInfosetDocumentTypeDeclMaskConst;
extern const int FastInfosetDocumentTypeSystemIdFlagConst;
extern const int FastInfosetDocumentTypePublicIdFlagConst;
extern const int FastInfosetElementConst;
extern const int FastInfosetElementAttrFlagConst;
extern const int FastInfosetElementNamespacesFlagConst;
extern const int FastInfosetElementLiteralQNameFlagConst;
extern const int FastInfosetNamespaceAttrConst;
extern const int FastInfosetNamespaceAttrMaskConst;
extern const int FastInfosetNamespaceAttrNameConst;
extern const int FastInfosetNamespaceAttrPrefixConst;
extern const int FastInfosetNamespaceAttrPrefixNameMaskConst;
extern const int FastInfosetAttrLiteralQNameFlagConst;
extern const int FastInfosetLiteralQNamePrefixNamespaceNameMaskConst;
extern const int FastInfosetLiteralQNamePrefixFlagConst;
extern const int FastInfosetLiteralQNameNamespaceNameFlagConst;
extern const int FastInfosetCharacterChunkConst;
extern const int FastInfosetCharacterChunkAddToTableFlagConst;
extern const int FastInfosetCharacterChunkUtf8FlagConst;
extern const int FastInfosetCharacterChunkUtf16FlagConst;
extern const int FastInfosetCharacterChunkRestrictedAlphabetFlagConst;
extern const int FastInfosetCharacterChunkEncodingAlgorithmFlagConst;
extern const int FastInfosetUnexpandedEntityRefConst;
extern const int FastInfosetUnexpandedEntityRefMaskConst;
extern const int FastInfosetUnexpandedEntitySystemIdFlagConst;
extern const int FastInfosetUnexpandedEntityPublicIdFlagConst;
extern const int FastInfosetNIStringAddToTableFlagConst;
extern const int FastInfosetNIStringUtf8FlagConst;
extern const int FastInfosetNIStringUtf16FlagConst;
extern const int FastInfosetNIStringRestrictedAlphabetFlagConst;
extern const int FastInfosetNIStringEncodingAlgorithmFlagConst;    
extern const quint8 FastInfosetTerminatorFlag;
extern const quint8 FastInfosetDoubleTerminatorFlag;
extern const int FastInfosetEncodingAlgorithmBuiltinEndConst;
extern const int FastInfosetEncodingAlgorithmApplicationStartConst;
extern const int FastInfosetEncodingAlgorithmApplicationMaxConst;
extern const int FastInfosetRestrictedAlphabetBuiltinEndConst;
extern const int FastInfosetRestrictedAlphabetApplicationStartConst;
extern const int FastInfosetRestrictedAlphabetApplicationMaxConst;
    
// String
extern const int FastInfosetOctetStringLengthSmallLimitConst;
extern const int FastInfosetOctetStringLengthMediumLimitConst;
extern const int FastInfosetOctetStringLengthMediumFlagConst;
extern const int FastInfosetOctetStringLengthLargeFlagConst;
extern const long long FastInfosetOctetStringMaxLengthConst;
    
extern const int FastInfosetOctetStringLength2ndBitSmallLimitConst;
extern const int FastInfosetOctetStringLength2ndBitMediumLimitConst;
extern const int FastInfosetOctetStringLength2ndBitMediumFlagConst;
extern const int FastInfosetOctetStringLength2ndBitLargeFlagConst;
extern const int FastInfosetOctetStringLength2ndBitSmallMaskConst;
extern const int FastInfosetOctetStringLength2ndBitValuesArray[4];
    
extern const int FastInfosetOctetStringLength5ndBitSmallLimitConst;
extern const int FastInfosetOctetStringLength5ndBitMediumLimitConst;
extern const int FastInfosetOctetStringLength5ndBitMediumFlagConst;
extern const int FastInfosetOctetStringLength5ndBitLargeFlagConst;
extern const int FastInfosetOctetStringLength5ndBitSmallMaskConst;
extern const int FastInfosetOctetStringLength5ndBitValuesArray[];

extern const int FastInfosetOctetStringLength7ndBitSmallLimitConst;
extern const int FastInfosetOctetStringLength7ndBitMediumLimitConst;
extern const int FastInfosetOctetStringLength7ndBitMediumFlagConst;
extern const int FastInfosetOctetStringLength7ndBitLargeFlagConst;
extern const int FastInfosetOctetStringLength7ndBitSmallMaskConst;
extern const int FastInfosetOctetStringLength7ndBitValuesArray[];
    
// Integer
extern const int FastInfosetOctetIntegerSmallLimitConst;
extern const int FastInfosetOctetIntegerMediumLimitConst;
extern const int FastInfosetOctetIntegerLargeLimitConst;
extern const int FastInfosetOctetIntegerMediumFlagConst;
extern const int FastInfosetOctetIntegerLargeFlagConst;
extern const int FastInfosetOctetIntegerLargeLargeFlagConst;
extern const int FastInfosetOctetIntegerMaxSize;

extern const int FastInfosetOctetInteger2ndBitSmallLimitConst;
extern const int FastInfosetOctetInteger2ndBitMediumLimitConst;
extern const int FastInfosetOctetInteger2ndBitLargeLimitConst;
extern const int FastInfosetOctetInteger2ndBitMediumFlagConst;
extern const int FastInfosetOctetInteger2ndBitLargeFlagConst;
extern const int FastInfosetOctetInteger2ndBitSmallMaskConst;
extern const int FastInfosetOctetInteger2ndBitMediumMaskConst;
extern const int FastInfosetOctetInteger2ndBitLargeMaskConst;
extern const int FastInfosetOctetInteger2ndBitValuesArray[];

extern const int FastInfosetOctetInteger3rdBitSmallLimitConst;
extern const int FastInfosetOctetInteger3rdBitMediumLimitConst;
extern const int FastInfosetOctetInteger3rdBitLargeLimitConst;
extern const int FastInfosetOctetInteger3rdBitMediumFlagConst;
extern const int FastInfosetOctetInteger3rdBitLargeFlagConst;
extern const int FastInfosetOctetInteger3rdBitLargeLargeFlagConst;
extern const int FastInfosetOctetInteger3thBitSmallMaskConst;
extern const int FastInfosetOctetInteger3rdBitMediumMaskConst;
extern const int FastInfosetOctetInteger3rdBitLargeMaskConst;
extern const int FastInfosetOctetInteger3rdBitLargeLargeMaskConst;
extern const int FastInfosetOctetInteger3rdBitValuesArray[];
    
extern const int FastInfosetOctetInteger4thBitSmallLimitConst;
extern const int FastInfosetOctetInteger4thBitMediumLimitConst;
extern const int FastInfosetOctetInteger4thBitLargeLimitConst;
extern const int FastInfosetOctetInteger4thBitMediumFlagConst;
extern const int FastInfosetOctetInteger4thBitLargeFlagConst;
extern const int FastInfosetOctetInteger4thBitLargeLargeFlagConst;
extern const int FastInfosetOctetInteger4thBitSmallMaskConst;
extern const int FastInfosetOctetInteger4thBitMediumMaskConst;
extern const int FastInfosetOctetInteger4thBitLargeMaskConst;
extern const int FastInfosetOctetInteger4thBitValuesArray[];

extern const quint8 cFastInfosetBinaryHeader[4];
extern const QString cFastInfosetDeclValuesArray[9];
        
extern const QString UTF8;
extern const QString UTF16BE;

extern const int FastInfosetRestrictedAlphabetNumericCharactersIndex;
extern const int FastInfosetRestrictedAlphabetDateTimeCharactersIndex;

namespace BuiltInRestrictedAlphabets
{
    const QString table[2] =
    {
        QStringLiteral("0123456789-+.E "),
        QStringLiteral("0123456789-:TZ ")
    };
}

extern const QString FastInfosetDuplicateAttributeString;
extern const QString FastInfosetAlphabetMustContain2orMoreCharsString;
extern const QString FastInfosetUnknownErrorString;
extern const QString FastInfosetIllegalStateString;
extern const QString FastInfosetDecodingNonIdentifyingString;
extern const QString FastInfosetAlphabetNotTerminatedCorrectlyString;
extern const QString FastInfosetUnexpecetedEOFString;
extern const QString FastInfosetOptinalValuesString;
extern const QString FastInfosetExternalVocabularyNotRegisteredString;
extern const QString FastInfosetNoExternalVocabulariesString;
extern const QString FastInfosetMissingNamespaceString;
extern const QString FastInfosetIIsNotTerminatedCorrectlyString;
extern const QString FastInfosetUnparsedEntitiesString;
extern const QString FastInfosetDecodingNotSupportedString;
extern const QString FastInfosetDecodingOctetsErrorString;
extern const QString FastInfosetDecodingIdentifyingString;
extern const QString FastInfosetDecodingIdentifyingStringForPrefix;
extern const QString FastInfosetDecodingNonEmptyOctetString;
extern const QString FastInfosetDecodingIndexOnSecondBitErrorString;
extern const QString FastInfosetDecodingForNamespaceNameString;
extern const QString FastInfosetUTF8EncodedString;
extern const QString FastInfosetUTF8EncodedNCNameString;
extern const QString FastInfosetIllegalNamespaceNameString;
extern const QString FastInfosetDeliminatorTooSmallString;
extern const QString FastInfosetMissingNamespaceStringName;
extern const QString FastInfosetWrongNamespaceNameString;
extern const QString FastInfosetNamespaceXMLNSBoundToPrefixErrorString;
extern const QString FastInfosetPrefixXMLNSBoundToNamespaceErrorString;
extern const QString FastInfosetPrefixIllegalString;
extern const QString FastInfosetNamespaceWithoutPrefixString;
extern const QString FastInfosetAlphabetNotPresentErrorString;
extern const QString FastInfosetAlphabetIdentifiersReservedString;
extern const QString FastInfosetNotFIDocumentErrorString;
extern const QString FastInfosetInvalidCallingGetPITargetString;
extern const QString FastInfosetInvalidCallingGetPIDataString;
extern const QString FastInfosetEncodingAlgorithmURIErrorString;
extern const QString FastInfosetCDATAEncodingIsNotSupportedString;
extern const QString FastInfosetCommentIIAlgorithmNotSupportedString;
extern const QString FastInfosetInvalidUUIDString;
extern const QString FastInfosetEncodingLengthErrorString;
extern const QString FastInfosetUnusedBits4String;
extern const QString FastInfosetUnusedBits8String;
extern const QString FastInfosetLengthNotMultipleOfUUIDString;
extern const QString FastInfosetUnsupportedBuiltInAlgorithmString;
extern const QString FastInfosetIdentifiers10to31ReservedString;
extern const QString FastInfosetRestrictedAlphabetNotPresentString;
extern const QString FastInfosetNamespaceURINotIndexedString;
extern const QString FastInfosetPrefixNotIndexedString;
extern const QString FastInfosetEncodedIntegerMaxSizeString;
extern const QString FastInfosetCharacterOutofAlphabetRangeString;
extern const QString FastInfosetEncodeCharacterAsUtf8FourByteString;
extern const QString FastInfosetDecodingAIIsString;
extern const QString FastInfosetDecodingEIIString;
extern const QString FastInfosetAIIqNameNotInScopeString;
extern const QString FastInfosetQNameOfEIINotInScopeString;
extern const QString FastInfosetDecodingAIIValueString;
extern const QString FastInfosetIllegalStateStringDecodingEII;
extern const QString FastInfosetIllegalStateStringDecodingEIIAfterAIIs;
extern const QString FastInfosetSecondOccurenceOfDTDIIString;
extern const QString FastInfosetProcessingIIWithEncodingAlgorithmString;
extern const QString FastInfosetProcessingInstructionIIsNotTerminatedCorrectlyString;
extern const QString FastInfosetQNameMissingNamespaceNameString;
extern const QString FastInfosetAlgorithmDataCannotBeReportedString;
extern const QString FastInfosetURINotPresentString;
extern const QString FastInfosetGetElementTextExpectTextOnlyString;
extern const QString FastInfosetExpectedStartOrEndString;
extern const QString FastInfosetInvalidCallingGetAttributeValueString;
extern const QString FastInfosetLocalNameIsEmptyString;
extern const QString FastInfosetPrefixIsEmptyString;
extern const QString FastInfosetNamespaceIsEmptyString;
extern const QString FastInfosetUnexpectedEventString;
extern const QString FastInfosetInvalidCallingGetNamespaceCountString;
extern const QString FastInfosetInvalidCallingGetNamespacePrefixString;
extern const QString FastInfosetMustBeOnStartElementString;
extern const QString FastInfosetEIInamespaceNameNotTerminatedCorrectlyString;
extern const QString FastInfosetAttributeWritingNotAllowedString;
extern const QString FastInfosetURIUnboundString;
extern const QString FastInfosetVectorMaxCapacityErrorString;
extern const QString FastInfosetDuplicateNamespaceAttributeString;
extern const QString FastInfosetMaxNumberOfCharactersString;

QTITAN_END_NAMESPACE

#endif //QTN_FASTINFOSET_CONSTS_H
