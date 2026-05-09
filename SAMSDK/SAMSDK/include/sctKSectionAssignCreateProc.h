/* -*- mode: c++ -*- */
#ifndef sctKSectionAssignCreateProc_h
#define sctKSectionAssignCreateProc_h

// Begin Local Includes
#include <modCPickProcedure.h>
#include <kseCSectionContainer.h>
#include <cowListString.h>

class modCErrorStep;
class brpPickMixedDimStep;
class rgnKSelectRegionStep;
class gmlGeometricComponent;
class modCDialogStep;
class ptoKPart;

class sctKSectionAssignCreateProc : public modCPickProcedure
{
public:
    sctKSectionAssignCreateProc();
    ~sctKSectionAssignCreateProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void StepAbortHook(const modCStep&);
    void BackupHook(const modCStep&);
    virtual int CancelOKHook(int unsavedGuiData, QString& outConfirmationMsg)
    {
        return unsavedGuiData ? BAILOUT_SAVE : BAILOUT_OK;
    }

private:
    void GetPickedRegions();
    void SelectSection();
    void GetSection();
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
        NO_MULTIPLE_SECTION_ASSIGNS_ON_EULERIAN,
        NO_ZERO_CELL_PARTS_IN_EULERIAN,
        NO_SUBSTRUCTURE
    };
    void ErrorStep(sctKErrorEnm, int action);

    rgnKSelectRegionStep* regionStep; // 1848, 231
    modCDialogStep* dialogStep; // 1856, 232
    modCErrorStep* errorStep; // 1864, 233

    //  variables to be set in step
    QString regionName; // 1872, 234; 1880, 235
    int regionType; // 1888, 472
    int regionSpace; // 1892, 473
    int partRegionCount; // 1896, 474
    int nmrCellRegions; // 1900, 475
    int nmrFaceRegions; // 1904, 476
    int nmrEdgeRegions; // 1908, 477
    int nmr3DSections; // 1912, 478
    int nmr2DSections; // 1916, 479
    int nmr1DSections; // 1920, 480
    int nmrAnyDSections; // 1924, 481
    int nmrPEGSections; // 1928, 482
    int nmrContinuumShells; // 1932, 483
    cowListString sctK_errors; // 1936
};
#endif  // #ifdef sctKSectionAssignCreateProc_h
