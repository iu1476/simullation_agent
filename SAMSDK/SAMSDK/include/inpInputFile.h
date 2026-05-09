/*   -*- mode: c++ -*-   */
#ifndef inpInputFile_h
#define inpInputFile_h

// Includes

// Forward declarations
class elieostream;

// Begin local includes

#include <inpKeyword.h>

#include <inpCoord.h>
#include <inpElement.h>
#include <inpMPartMap.h>
#include <inpMSetMap.h>
#include <inpMSurfaceMap.h>
#include <inpTransformationMap.h>
#include <inpMInstancePartNameMap.h>
#include <inpModelParameters.h>
#include <cowMapString2String.h>

// Class definition

class inpInputFile
{
    friend class inpKImporter;
public:

    inpInputFile();
    ~inpInputFile();

    void RemovePeriods();
    void InheritPartMap(inpMPartMap&, bool CAECompatible);
    void CheckImportValidity(bool CaeCompatible = false);
    void ClassifyRestartJob();
    void AdjustMapsForSymModelGen();
    void AdjustMapsReflectModel(int elemOffset, int nodeOffset);
    void AdjustMapsRevolveModel(int elemOffset, int nodeOffset,
        int subdivisions);
    void Parse(QString fileName = QString());

    bool FeatureEnhanced() const { return featureEnhanced; }
    bool OldSurfaceSyntax() const { return oldSurfaceSyntax; }
    bool NoRenumbering() const { return noRenumbering; }
    bool IsFlattenedFilePrinted() const { return printFlattenedFile; }
    bool IsRestartJob() const { return restartJob; }
    bool IsPureRestartJob() const { return isPureRestartJob; }
    bool IsSymModelGen() const { return isSymModelGen; }
    void ModifyScopedNames();
    void ModifyScopedNames(const QString& assemblyName);
    void SetNoRenumbering(bool flag) { noRenumbering = flag; }
    void SetRestartJob(bool flag) { restartJob = flag; }
    void SetNumberRestartSteps(int nsteps) { numberRestartSteps = nsteps; }
    void SetPrintFlattenedFile(bool flag) { printFlattenedFile = flag; }
    int NumberKeywords() const { return keywords.Length(); }
    inpKeyword& GetKeyword(int n) { return keywords.Get(n); }
    const inpKeyword& ConstGetKeyword(int n) const
    {
        return keywords.ConstGet(n);
    }
    const inpKeywordList& ConstGetKeywords() const { return keywords; }
    inpKeywordList& GetKeywords() { return keywords; }

    const inpCoordMap& ConstGetPartCoordMap() const { return partCoordMap; }
    const inpElementMap& ConstGetPartElementMap() const {
        return partElementMap;
    }
    const inpMSetMap& ConstGetPartNsetMap() const { return partNsets; }
    const inpMSetMap& ConstGetPartElsetMap() const { return partElsets; }
    const inpMSurfaceMap& ConstGetPartSurfaceMap() const {
        return partSurfaces;
    }

    const inpCoordMap& ConstGetAssemblyCoordMap() const {
        return assemblyCoordMap;
    }
    const inpElementMap& ConstGetAssemblyElementMap() const {
        return assemblyElementMap;
    }
    const inpMSetMap& ConstGetAssemblyNsetMap() const { return assemblyNsets; }
    const inpMSetMap& ConstGetAssemblyElsetMap() const {
        return assemblyElsets;
    }
    const inpMSurfaceMap& ConstGetAssemblySurfaceMap() const {
        return assemblySurfaces;
    }
    const inpTransformationMap& ConstGetAssemblyTransformationMap() const {
        return assemblyTransformations;
    }

    // Place keywords under their suboptions
    void Classify(bool CAECompatible);
    void ReorganizeKeywords(bool CAECompatible);

    // Look for out of place keywords; enforce rules about rigid bodies
    void CheckOutOfPlace();

    // Expand supported keywords, parameter names to full
    // Return list of unsupported keywords
    void ExpandKeywords();

    // Update model max parameters
    void setModelParameters();
    const inpModelParameters& getModelParameters() const { return modelParams; }

    // Print the input file
    void Print(elieostream&) const;

    static QString TakeOutSpacesOutsideQuoted(const char*);
    static void ExpandImpedance(inpKeyword&);
    static void ExpandImpedanceProperty(inpKeyword&);
    static void ExpandSelectEigenmodes(inpKeyword&);
    static void ExpandSimpedance(inpKeyword&);
    static void ExpandSurface(inpKeyword&);

    const inpMSetMap& ConstGetRestartNewNsets() const {
        return restartNewNsets;
    }
    const inpMSetMap& ConstGetRestartNewElsets() const {
        return restartNewElsets;
    }
    const inpMSurfaceMap& ConstGetRestartNewSurfaces() const {
        return restartNewSurfaces;
    }

    const inpMIdMap& ConstGetNodeMap() const { return nodeMap; }
    const inpMIdMap& ConstGetElemMap() const { return elemMap; }

    void SetIncludePath(const QString& path) { includePath = path; }
    const QString& GetIncludePath() const { return includePath; }

    const inpMInstancePartNameMap& ConstGetInstancePartNames() const {
        return instancePartNames;
    }
    const cowMapString2String& ConstGetInstancePartNameMap() const {
        return _instancePartNames;
    }

    bool IsParameterized() const { return isParameterized; }
    const QString& GetInputFileName() const { return m_inputFileName; }

    void FakeEnhancements(bool CAECompatible);

    inpKeywordList unresolvedElsetKeywords;

    bool InOdbConverter() const { return inOdbConverter; }
    void SetInOdbConverter() { inOdbConverter = true; }

private:

    void Reorganize();
    void ExtractPartMaps(bool CAECompatible);
    void ExtractAssemblyMaps(bool CAECompatible);
    // Add assembly, part instances to old m_inputFiles
    void ProhibitPeriodInNames(const inpKeywordList&);
    void MergeInstancePartNames(inpMInstancePartNameMap&,
        const inpMInstancePartNameMap&);

    //    static cowMapString2Int CountNodeElementKeywords(
    //	const QString& keywordName,
    //	const QString& keywordEndName,
    //	const QString& printableKeywordName,
    //	const QString& printableKeywordEndName,
    //	const inpKeywordList&);

    void DiscardEmptyKeywords();
    void DeleteSetsWhichShouldNotBeImported();
    cowListString GatherSetNamesFromData(const inpDataArray&);

    // Map of valid keywords

    inpKeywordList keywords; // All keywords
    inpKeywordList surfaceKeywords;  // for part-map-only analysis
    int stepCounter;
    bool featureEnhanced;     // Contains assemblies and part instances flag
    bool oldSurfaceSyntax;    // uses old style *SURFACE DEFINITION, etc.
    bool noRenumbering;
    bool restartJob;
    int numberRestartSteps;
    bool isPureRestartJob;  // not IMPORT, SYMMETRIC MODEL GENERATION, etc
    bool isImportJob;
    bool isSymModelGen;
    bool isMapSolution;
    bool printFlattenedFile;
    bool importParts;
    bool isParameterized;
    bool inOdbConverter;

    QString m_inputFileName;

    inpCoordMap partCoordMap;
    inpElementMap partElementMap;
    inpMSetMap partNsets;
    inpMSetMap partElsets;
    inpMSurfaceMap partSurfaces;

    inpCoordMap assemblyCoordMap;
    inpElementMap assemblyElementMap;
    inpMSetMap assemblyNsets;
    inpMSetMap assemblyElsets;
    inpMSurfaceMap assemblySurfaces;
    inpTransformationMap assemblyTransformations;
    // The following are needed for a restart analysis. Upon inheriting
    // assemblyNsets, etc. from the old part map, the node/element 
    // numbers need to be transformed back from global to local, since
    // operations such as adding new sets require that the numbering be
    // local instead of global.
    inpMIdMap nodeMap;
    inpMIdMap elemMap;

    // The following are needed for generalized restart jobs, where
    // new nodes/elements may be defined. For these, fake enhancement
    // is performed and the following data structures are used to store
    // the new sets before merging them with the old ones.
    inpMSetMap restartNewNsets;
    inpMSetMap restartNewElsets;
    inpMSurfaceMap restartNewSurfaces;

    inpMIdMap importNodeMap;
    inpMIdMap importElemMap;

    inpMSetMap importedNodeSets;
    inpMSetMap importedElemSets;
    inpMSurfaceMap importedSurfaces;
    cowListString _importedInstanceNames;

    QString includePath;
    cowListString errors;
    inpMInstancePartNameMap instancePartNames;
    cowMapString2String _instancePartNames;

    inpModelParameters modelParams;
};

#endif