/* -*- mode: c++ -*- */
#ifndef gmlGeometryTranslator_h
#define gmlGeometryTranslator_h


// Begin Local Includes
#include <caxEnum.h>
#include <QString>
#include <cowListString.h>
#include <cowMapString2String.h>

//
// Forward Declarations
//
class ftrCmdClient;

///
// Class for translating geometry files into different formats.
//
class gmlGeometryTranslator
{
public:
    ///
    // Translates Step file to ACIS Sat file.
    //
    // stepfile      - Name of the Step file.
    // satfile       - Name of the Sat file
    // scale         - Scale factor.
    // scaleFromFile - 
    void StepToSat(QString stepfile,
        QString satfile,
        double     scale,
        bool       scaleFromFile) const;

    ///
    // Translates ACIS Sat file to Step file.
    //
    // stepfile  - Name of the Step file.
    // satfile   - Name of the Sat file
    //
    void SatToStep(QString stepfile,
        QString satfile) const;

    ///
    // Translates Vda file to ACIS Sat file.
    //
    // vdafile       - Name of the Step file.
    // satfile       - Name of the Sat file
    // scale         - Scale factor.
    // scaleFromFile - 
    //
    void VdaToSat(QString vdafile,
        QString satfile,
        double     scale,
        bool       scaleFromFile,
        caxGMType topology) const;

    ///
    // Translates ACIS Sat file to Vda file.
    //
    // vdafile   - Name of the VDA file.
    // satfile   - Name of the Sat file
    //
    void SatToVda(QString vdafile,
        QString satfile) const;

    ///
    // Translates Iges file to ACIS Sat file.
    //
    // igesfile      - Name of the Step file.
    // satfile       - Name of the Sat file
    // trimpref      - 
    // msbo_on       -
    // scale         - Scale factor.
    // sState        -
    // blank_ents    -
    // unite_wires   -
    // scaleFromFile - 
    // pre66         -
    //
    void IgesToSat(QString igesfile,
        QString satfile,
        int      trimpref,
        bool       msbo_on,
        double     scale,
        int      sState,
        bool       blank_ents,
        bool       unite_wires,
        bool       scaleFromFile,
        bool       pre66) const;

    // Translates ACIS Sat file to Iges file.
    //
    // igesfile    - Name of the Iges file.
    // satfile     - Name of the Sat file
    // flavor_type - 
    //
    void SatToIges(QString igesFile,
        QString satFile,
        int        flavor_type) const;

    ///
    // Translates CatiaV4 file to ACIS Sat file.
    //
    // catiaModelFile - Name of the Catia model file.
    // satfile        - Name of the Sat file
    // topology       - Type of topology.
    // units          - 
    // deleteTemp     - "True" to delete the temporary files,
    //                  "false" otherwise. 
    //
    void CatiaV4ToSat(QString catiaModelFile,
        QString satFile,
        caxGMType topology,
        bool       units,
        bool       deleteTemp) const;


    ///
    // Translates CatiaV5 file to ACIS Sat file.
    //
    // catiaModelFile - Name of the Catia .CATPart/.CATProduct file
    // satfile        - Name of the Sat file
    // topology       - Type of topology.
    // units          - whether to convert units to mm or retain original units
    // uniteCATPart   - whether to combine bodies in CATPart or not
    // PID            - *mask* indicating what persistent ids to translate
    // PName          - *mask* indicating what persistent names to translate
    //                   mask can be face: 4, edge: 2, vertex: 1 or 4|2|1
    // deleteTemp     - "True" to delete the temporary files,
    //                  "false" otherwise. 
    // userServer     - "True" to keep process alive
    //
    void CatiaV5ToSat(QString catiaFile,
        QString satFile,
        caxGMType topology,
        QString units,
        bool       uniteCATPart,
        int        PID,
        int        PName,
        bool       deleteTemp,
        bool       useServer = true) const;

    ///
    // Translates parasolid file to ACIS Sat file.
    //
    // parasolidFile  - Name of the Parasolid file.
    // satfile        - Name of the Sat file
    // topology       - Type of topology.
    // deleteTemp     - "True" to delete the temporary files,
    //                  "false" otherwise.
    void ParasolidToSat(QString parasolidModelFile,
        QString satFile,
        caxGMType topology,
        bool       deleteTemp) const;

    ///
    // Translates granite file to ACIS Sat file.
    //
    // proEModelFile  - Name of the ProE model file
    // satfile        - Name of the Sat file
    // topology       - Type of topology.
    // deleteTemp     - "True" to delete the temporary files,
    //                  "false" otherwise. 
    void GraniteToSat(QString proEModelFile,
        QString satFile,
        caxGMType topology,
        bool       deleteTemp) const;

    ///
    // Translates Enf file to ACIS Sat file.
    //
    // enfFile           - Name of the Enf file
    // satfile           - Name of the Sat file
    // type              - File type.
    // topology          - Type of topology.
    // units             - Scale factor.
    // directTranslation - 
    //
    void EnfToSat(QString enfFile,
        QString satFile,
        QString type,
        caxGMType topology,
        bool       units,
        bool       directTranslation = false) const;

    ///
    // Translates ACIS Sat file to Enf file.
    //
    // enfFile - Name of the Enf file.
    // satfile - Name of the Sat file.
    // type    - File type.
    //
    void SatToEnf(QString enfFile,
        QString satFile,
        QString type) const;

    ///
    // Translates parasolid file to Eaf file.
    //
    // parasolidFile - Name of the Parasolid file.
    // eafFile       - Name of the Eaf file without extension.
    // enfFile       - Intermediate enf file without extension.
    // partListFile  - File containing selected part's component ids.
    // genSatFiles   - Generate SAT files.
    // topology      - Type of topology requested.
    //
    void ParasolidToEaf(const QString& parasolidFile,
        const QString& eafFile,
        const QString& enfFile,
        const QString& partListFile,
        bool               genSatFiles,
        const caxGMType& topology = cax_SOLID_GM) const;

    ///
    // Translates CatiaV4 model file to Eaf file.
    //
    // catiav4File   - Name of the Parasolid file.
    // eafFile       - Name of the Eaf file without extension.
    // enfFile       - Intermediate enf file without extension.
    // partListFile  - File containing selected part's component ids.
    // genSatFiles   - Generate SAT files.
    // topology      - Type of topology requested.
    //
    void CatiaV4ToEaf(const QString& catiaV4File,
        const QString& eafFile,
        const QString& enfFile,
        const QString& partListFile,
        bool               genSatFiles,
        const caxGMType& topology = cax_SOLID_GM) const;

    ///
    // Translates Enf file to Eaf file.
    //
    // enfFile      - Name of the enf file without extension.
    // eaffile      - Name of the Eaf file without extension.
    // partListFile - File containing component ids matching the component ids
    //                in the eaf file.
    // fileType     - Type of ENF file.
    // genSatFiles  - "True" to generate sat files, "false" otherwise.
    // join         - "True" to join multiple bodies to single body, "false"
    //                otherwise.
    // topology     - Type of topology requested.
    //
    // NOTE:
    //   1. If the partListFile is specified and genSatFiles is "false", the
    //      routine will still generate the sat files.
    //   2. If the partListFile is empty and genSatFiles is "true", all the
    //      associated Sat files will be generated.
    //   3. If the partListFile is empty and genSatfiles is "false", only
    //      Eaf file will be generated.
    //
    void EnfToEaf(const QString& enfFile,
        const QString& eafFile,
        const QString& partListFile,
        const QString& fileType,
        bool               genSatFiles,
        bool               join,
        const caxGMType& topology = cax_SOLID_GM) const;


    ///
    // Creates temporary Sat file name.
    //
    // origFileName - Original file name
    //
    // Return temporary Sat file name.
    //
    QString CreateSatFileName(const QString& origFileName) const;

    ///
    // Checks if the given file name is a valid one.
    //
    // name   - Name of the file.
    // IOtype - 
    //
    void CheckLegalFileName(const QString& name,
        const QString& IOtype) const;

    ///
    // Applies ProE tags to the topological entities.
    //
    // acisFile - Name of the ACIS Sat file.
    // xmlFile  - Xml file containing the ProE tags.
    //
    void ApplyPersistentTags(const QString& acisFile,
        const QString& xmlFile) const;

    static void TerminateCatiav5Translator();
    static void TerminateProEServer();

    void StartProEServer(const QString& cadVersion, int& portNum) const;
    static void StopProEServer(int portNum, int nAttempts = 24, bool issueMsgsAndCleanup = true);

    bool UpdateProEParameters(const QString& paramFile,
        const QString& partFile,
        const QString& partUid,
        int cadPort,
        QString& eafFile)const;


private:

    void EnfToSat_Private(QString enfFile,
        QString satFile,
        QString type,
        caxGMType topology,
        bool       units,
        bool       directTranslation = false) const;

    void EnfToEaf_Private(const QString& enfFile,
        const QString& eafFile,
        const QString& partListFile,
        const QString& fileType,
        bool               genSatFiles,
        bool               join,
        const caxGMType& topology = cax_SOLID_GM) const;
    ///
    // Translates Parasolid file to Enf file.
    //
    // parasolidFile - Name of the Parasolid file.
    // enfFile       - Name of the Enf file.
    //
    void ParasolidToEnf(const QString& parasolidFile,
        const QString& enfFile) const;

    ///
    // Translates CatiaV4 model file to Enf file.
    //
    // catiaV4File - Name of the Parasolid file.
    // enfFile     - Name of the Enf file.
    // topology    - Type of topology requested.
    //
    void CatiaV4ToEnf(const QString& catiaV4File,
        const QString& enfFile,
        const caxGMType& topology = cax_SOLID_GM) const;


    //
    // Launches a non-daemon CATIA V5 translation process
    //
    // cadFileName - Name of catia file (no path)
    // args        - Arguments for translation
    // path        - Path to catia translator
    // checkinLic  - When to checkin the checked out license or not
    void CatiaV5ToSat(const QString& cadFileName,
        const cowListString& args,
        const QString& path,
        bool  checkinLic) const;

    ///
    // Returns the file type argument for the given file type.
    //
    // fileType - File type.
    //
    // Return file type argument.
    //
    QString FileTypeArgument(const QString& fileType) const;

    ///
    // Spawns a process.
    //
    // exePath  - Path to the executable.
    // args     - Executable argument list.
    // fileType - File type.
    // envVar   - Map of environment variables.
    // spawnD   - Spawn a server process
    // 
    void SpawnProcess(
        const QString& exePath,
        const cowListString& args,
        const QString& fileType,
        cowMapString2String          env_var = cowMapString2String(),
        bool                          spawnD = false) const;

    ///
    // Spawns a process.
    //
    // exePath  - Path to the executable.
    // args     - Executable argument list.
    // fileType - File type.
    // logFile  - Log file.
    //
    void Spawn(const QString& exePath,
        const cowListString& args,
        const QString& fileType,
        const QString& logFile = "") const;


    ///
    // Gets the contents of catia model file.
    //
    // fileName - Name of the Catia file.
    //
    // Return contents of the Catia model file.
    //
    QString GetContentsOfCatiaFile(const QString& fileName) const;

    ///
    // Gets the command client.
    //
    ftrCmdClient* GetCommandClient() const;

    ///
    // Gets ENF to SAT file translation argument list.
    //
    // argList   - Arg list to be filled in.
    // fileType  - File type.
    // topology  - Topology type.
    // units     - Units flag.
    // join      - "True" to join multiple bodies to single body, "false"
    //             otherwise.
    // qEnfToEaf - "True" indicate if enf file is being converted into EAF,
    //             "false" otherwise.
    //
    void GetEnfToSatArgList(cowListString& argList,
        const QString& fileType,
        const caxGMType& topology,
        bool                    units,
        bool                    join,
        bool                    qEnfToEaf) const;
}; // Class gmlGeometryTranslator

#define gmlTRANSLATOR_MISSING "The geometry translator is not installed.\n\nPlease contact your system Administrator for further assistance."
#define gmlTRANSLATOR_PLATFORM "The geometry translator is not available on this platform.\n\nPlease contact support for further assistance."
#define gmlTRANSLATOR_FAILED(type) ("The file cannot be read. It may be corrupt or not a valid \n%s file.",type)
#define gmlTRANSLATOR_LIC_MISSING "The requested geometry translator license is not available.\n\nPlease contact your system Administrator for further assistance."
#define gmlTRANSLATOR_COMM_BROKE "Communication with translation process failed.\n\nPlease try again or contact support."

#endif  // #ifdef gmlGeometryTranslator_h