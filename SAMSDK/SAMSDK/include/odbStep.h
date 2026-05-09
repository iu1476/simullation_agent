#ifndef odbStep_h
#define odbStep_h

// Begin local includes
#include <odbEnum.h>
#include <odbFrame.h>
//TODO

#include <odbSequenceFrame.h>
#include <odbLoadCaseRepository.h>
/*
#include <odbHistoryRegionRepository.h>
#include <odbAssembly.h>
#include <odbRestartRequest.h>
*/
// End local includes

// Forward declarations
class ddbStep;
COWCOW_DECL(ddbStep);
class ddbDdbStep;
COWCOW_DECL(ddbDdbStep);
class ddbAssembly;
COWARRAYCOW_DECL(ddbAssembly);
class odbSequenceNodalDofs;
class odbOdb;
COWCOW_DECL(odbOdb);

class odbStep 
{
public:
    // member access
    QString                  name() const;
    QString                  description() const;
    int                         number() const;
    odbEnum::odbDomainEnum    domain() const;
    QString                  procedure() const;
    double                      timePeriod() const;
    double                      totalTime() const;
    QString                  previousStepName() const;
    // TODO
    //odbSequenceInt             retainedEigenModes() const;
    //odbSequenceNodalDofs       retainedNodalDofs() const;
    //odbSequenceNodalDofs       eliminatedNodalDofs() const;
    bool                        nlgeom() const;
    bool isAnalysisStep() const;
    bool isPerturbation() const;

    double              mass() const;
    //odbSequenceDouble  massCenter() const;
    //odbSequenceDouble  inertiaAboutCenter() const;
    //odbSequenceDouble  inertiaAboutOrigin() const;
    //double              acousticMass() const;
    //odbSequenceDouble  acousticMassCenter() const;


    // frame
    odbFrame Frame(int no,
                    double xVal,
                    const QString& description="");
    
    odbFrame Frame(const odbLoadCase& lc,
                    const QString& description="");
    odbFrame Frame(const odbLoadCase& lc,
                    const QString& description,
                    double frequency);
    
    odbFrame& frames(int frameNo);
    const odbFrame& frames(int frameNo) const;
    odbSequenceFrame& frames();
    const odbSequenceFrame& frames() const;

    void setDefaultDeformedField(const odbFieldOutput&);

    /*


    // history
    
    odbHistoryRegion& HistoryRegion(const QString& name,
			             const QString& description,
                                     const odbHistoryPoint& );
    odbHistoryRegion& HistoryRegion(const QString& name,
			             const QString& description,
                                     const odbNode& );
    odbHistoryRegion& HistoryRegion(const QString& name,
			             const QString& description,
                                     const odbHistoryPoint&,
                                     const odbLoadCase& );
    odbHistoryRegion& HistoryRegion(const QString& name,
			             const QString& description,
                                     const odbNode&,
                                     const odbLoadCase& );
    odbHistoryRegionRepository& historyRegion(); // Deprecated after 6.2
    odbHistoryRegionRepository& historyRegions();
    const odbHistoryRegionRepository& historyRegions() const;

    // loadCases
    odbLoadCase& LoadCase(const QString& name);
    odbLoadCaseRepository& loadCases();
    const odbLoadCaseRepository& loadCases() const;

    // solverInput snippet
    void setSolverInput(const QString& solverInput);
    QString solverInput() const;

    // default fields
    void setDefaultField(const odbFieldOutput& );

    // Restart Requests
    const odbRestartRequest &RestartRequest(const int &numberOfIntervals=0, const int &frequency=0,
                                const bool &overlay=false, const bool &timeMarks=false);
    const odbRestartRequest &getRestartRequest() { return m_restartRequest.ConstGet(); }
    //
    bool update();

    // history and frame utility function
    odbHistoryRegion& getHistoryRegion( const odbHistoryPoint& point );
    odbHistoryRegion& getHistoryRegion( const odbHistoryPoint& point,
                                         const odbLoadCase& loadCase );
    */
    //odbFrame getFrame( double frameValue,
    //                    odbEnum::odbMatchEnum=odbEnum::CLOSEST );
    //odbFrame getFrame( const odbLoadCase&,
    //                    double frameValue = -1.0,
    //                    odbEnum::odbMatchEnum=odbEnum::CLOSEST );

private:
    QString               m_name; //4 8
    QString               m_description;//16
    odbEnum::odbDomainEnum m_domain;   //32
    QString               m_procedure;
    QString               m_previousStepName;  //51

    bool IsRead;

    ddbStepCOW                 m_step;  //80
    ddbAssemblyCOW             m_rootAssy;  // 104
    ddbDdbStepCOW              m_modelStep;

    odbSequenceFrame           m_frameContainer;//112
    // todo
    //odbHistoryRegionRepository m_historyRegionCon;
    //odbLoadCaseRepository      m_loadCaseContainer;
    //odbRestartRequestCOW m_restartRequest;



public:   // undocumented and unsupported

    // For a RESULTS step
    
    odbStep(const QString&         name,
                const ddbStep&        step,
                const QString&      descrip,
                const ddbAssembly&    assy,
                const odbOdb&         parent,
                odbEnum::odbDomainEnum    domain=odbEnum::TIME,
                const QString&      previousStep="",
                const QString&      procedure="");

    // For a MODEL step
    odbStep(const ddbDdbStep& modelStep);
    // Needed for container
    odbStep();

    // utility functions
    void Read();
    void ReadFrameCon();
    void ReadFrame(int frameNo);
    void ReadHistories();
    void ClearFrameContainer() const;

    // find all matching frames and return their ids
    //odbSequenceInt findFrames( double frameValue,
    //                            odbEnum::odbMatchEnum=odbEnum::CLOSEST ) const;
    //odbSequenceInt findFrames( const odbLoadCase&,
    //                            double frameValue = -1.0,
    //                            odbEnum::odbMatchEnum=odbEnum::CLOSEST ) const;

    const ddbStep& ConstDdbStep() const
        { return m_step.ConstGet(); }
    ddbStep& DdbStep()
        { return m_step.Get(); }
};

COWCOW_DECL(odbStep);

#endif // odbStep_h
