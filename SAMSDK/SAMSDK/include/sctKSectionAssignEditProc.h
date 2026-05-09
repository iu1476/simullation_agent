#ifndef sctKSectionAssignEditProc_h
#define sctKSectionAssignEditProc_h

#include <gslPersistentVector.h>
#include <modCPickProcedure.h>
#include <kseCSectionContainer.h>
#include <omuVarrayPtr.h>
#include <rgnCRegion.h>
#include <cowListString.h>

class modCErrorStep;
class brpPickMixedDimStep;
class rgnKSelectRegionStep;
class gmlGeometricComponent;
class modCDialogStep;
class ptoKPart;
class rgnKRegion;

class sctKSectionAssignEditProc : public modCPickProcedure
{
public:
	sctKSectionAssignEditProc();
	~sctKSectionAssignEditProc();

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void StepAbortHook(const modCStep&);
	void BackupHook(const modCStep& step);
	virtual int CancelOKHook(int unsavedGuiData, QString& outConfirmationMsg)
	{
		return unsavedGuiData ? BAILOUT_SAVE : BAILOUT_OK;
	}

private:
    void StartDialogStep();
    bool GetPickedRegions();

    void AssignmentCommand(
        const QString& sectionName,
        int offsetType,
        const double offset,
        const QString& offsetField,
        int thicknessAssignment,
        int beamOriType,
        const gslPersistentVector& beamOriVector,
        const QString& beamOriField,
        int beamOffsetType,
        const gslPersistentVector& beamOffsetVector,
        const QString& beamOffsetField,
        int typ
    );
    void SetRegionStep();
    void SetNumberOfRegions(const ptoKPart*);
    void SetNumberOfSections(const ptoKPart*, const kseCSectionContainer&);

    bool CheckValid(const ptoKPart*);

    const ptoKPart* CurrentPart() const;

    enum sctKErrorEnm
    {
        NO_PART_IN_VIEWPORT = 0,
        NO_SECTIONS_IN_MODEL,
        INVALID_REGION_DIM,
        MIXED_REGIONTYPES_SELECTED,
        NO_3D_SECTIONS,
        NO_2D_SECTIONS,
        NO_1D_SECTIONS,
        NO_SECTION_ON_RIGID_PART,
        NO_3D_2D_1D_SECTIONS,
        NO_3D_1D_SECTIONS,
        NO_2D_1D_SECTIONS,
        NO_3D_2D_SECTIONS,
        FULL_PART_ONLY,
        NO_ZERO_CELL_PARTS_IN_EULERIAN,
        NO_SUBSTRUCTURE
    };

    void ErrorStep(sctKErrorEnm, int action);

    rgnKRegion* HighlightRegion(const rgnCRegion& regionRef, int level = 1);
    rgnKRegion* DehighlightRegion(rgnKRegion* region, int level = 1);

    // Steps needed by procedure
    rgnKSelectRegionStep* regionStep; // 1848, 231
    modCDialogStep* dialogStep; // 1856, 232
    modCErrorStep* errorStep; // 1864, 233

    //  variables to be set in step
    int regionType; // 1872, 468
    int partRegionCount; // 1876, 469
    int nmrCellRegions; // 1880, 470
    int nmrFaceRegions; // 1884, 471
    int nmrEdgeRegions; // 1888, 472
    int nmr3DSections; // 1892, 473
    int nmr2DSections; // 1896, 474
    int nmr1DSections; // 1900, 475
    int nmrAnyDSections; // 1904, 476
    int nmrPEGSections; // 1908, 477
    int nmrContinuumShells; // 1912, 478
    int index; // 1916, 479
    int space; // 1920, 480
    int analysis; // 1924, 481
    int offsetType; // 1928, 482
    int thicknessAssignment; // 1932, 483
    QString sectionName; // 1936, 242; 1944, 243
    QString sectionType; // 1952, 244; 1960, 245
    QString materialName; // 1968, 246; 1976, 247
    QString regionName; // 1984, 248; 1992, 249
    QString regionTmpCmd; // 2000, 250; 2008, 251
    QString regionCmd; // 2016, 252; 2024, 253
    QString offsetField; // 2032, 254; 2040, 255
    bool regionEdited; // 2048 flag for region being edited
    rgnKRegion* region; // 2056, 257
    double offset; // 2064, 258
    omuVarrayPtr hits; // 2072
    cowListString sctK_errors; // 2104, 526
    bool populateDialog; // 2136

    int beamOriType;
    gslPersistentVector beamOriVector;
    QString beamOriField;

    int beamOffsetType;
    gslPersistentVector beamOffsetVector;
    QString beamOffsetField;
};
#endif