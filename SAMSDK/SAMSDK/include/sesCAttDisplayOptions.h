/* -*- mode: c++ -*- */
#ifndef sesCAttDisplayOptions_h
#define sesCAttDisplayOptions_h

// Begin local includes
#include <QString>
#include <cowListString.h>

class sesCAttDisplayOptions
{
    friend class sesCDisplayOptions;
public:
    // Constructor, Destructor
    sesCAttDisplayOptions();
    ~sesCAttDisplayOptions();

    typedef bool (sesCAttDisplayOptions::* getValueMethod)(void) const;

    typedef struct
    {
        int nameId;
        QString keyword;
        bool defaultValue;
        getValueMethod pfn;
        QString name() const;
        QString transName() const;
    } attributeTable;

    typedef struct
    {
        int nameId;
        QString keyword;
        const attributeTable* attribute;
        QString name() const;
        QString transName() const;
    } categoryTable;

    typedef struct
    {
        int nameId;
        QString keyword;
        const categoryTable* category;
        QString name() const;
    } typeTable;

    QString GetLabel(const QString& keyword) const;

    cowListString GetCategories(const QString& keyword) const;

    cowListString GetAttributes(const QString& keyword, const QString& catKeyword) const;

    bool GetValue(const QString& keyword, const QString& catKeyword,
        const QString& attKeyword, bool defaultValue = false) const;


    // Access methods
    bool Loads() const { return loads; }
    bool Bcs() const { return bcs; }
    bool Fields() const { return fields; }
    bool Interactions() const { return interactions; }
    bool AdaptiveMeshConstraints() const { return adaptiveMeshConstraints; }
    bool Constraints() const { return constraints; }

    bool Connectors() const { return connectors; }
    bool CnxEndPts() const { return cnxEndPts; }
    bool CnxAxes() const { return cnxAxes; }
    bool CnxLabels() const { return cnxLabels; }
    bool CnxTags() const { return cnxTags; }
    bool EngineeringFeatures() const { return engineeringFeatures; }
    bool SectionAssignments() const { return sectionAssignments; }
    bool ConcentratedForce() const { return concentratedForce; }
    bool Moment() const { return moment; }
    bool Pressure() const { return pressure; }
    bool PipePressure() const { return pipePressure; }
    bool ShellEdgeLoad() const { return shellEdgeLoad; }
    bool SurfaceTraction() const { return surfaceTraction; }
    bool BodyForce() const { return bodyForce; }
    bool LineLoad() const { return lineLoad; }
    bool Gravity() const { return gravity; }
    bool BoltLoad() const { return boltLoad; }
    bool PegLoad() const { return pegLoad; }
    bool RotationalInertial() const { return rotationalInertialLoad; }
    bool CoriolisForce() const { return coriolisForce; }
    bool ConnectorForce() const { return connectorForce; }
    bool ConnectorMoment() const { return connectorMoment; }
    bool InertiaRelief() const { return inertiaRelief; }
    bool FluidRefPressure() const { return fluidRefPressure; }

    bool BodyHeatFlux() const { return bodyHeatFlux; }
    bool SurfaceHeatFlux() const { return surfaceHeatFlux; }
    bool ConcentratedHeatFlux() const { return concentratedHeatFlux; }

    bool ConcentratedPoreFluid() const { return concentratedPoreFluid; }
    bool SurfacePoreFluid() const { return surfacePoreFluid; }
    bool HydroFluidFlow() const { return hydroFluidFlow; }

    bool ConcentratedCharge() const { return concentratedCharge; }
    bool ConcentratedCurrent() const { return concentratedCurrent; }
    bool SurfaceCharge() const { return surfaceCharge; }
    bool SurfaceCurrent() const { return surfaceCurrent; }
    bool BodyCharge() const { return bodyCharge; }
    bool BodyCurrent() const { return bodyCurrent; }

    bool InwardVolAccel() const { return inwardVolAccel; }

    bool BodyConcentrationFlux() const { return bodyConcentrationFlux; }
    bool SurfaceConcentrationFlux() const { return surfaceConcentrationFlux; }
    bool ConcentratedConcentrationFlux() const { return concentratedConcentrationFlux; }

    bool Displacement() const { return displacement; }
    bool Velocity() const { return velocity; }
    bool Acceleration() const { return acceleration; }
    bool Symmetry() const { return symmetry; }
    bool ConnectorDisplacement() const { return connectorDisplacement; }
    bool ConnectorVelocity() const { return connectorVelocity; }
    bool ConnectorAcceleration() const { return connectorAcceleration; }

    bool FluidWallCondition() const { return fluidWallCondition; }
    bool FluidInletOutlet() const { return fluidInletOutlet; }

    bool DisplacementAdaptiveMeshConstraint() const { return displacementAdaptiveMeshConstraint; }
    bool VelocityAdaptiveMeshConstraint() const { return velocityAdaptiveMeshConstraint; }

    bool EulerianBC() const { return eulerianBC; }
    bool EulerianMotionBC() const { return eulerianMotionBC; }
    bool Temperature() const { return temperature; }
    bool MassFlow() const { return massFlow; }
    bool PorePressure() const { return porePressure; }
    bool FluidCavityPressure() const { return fluidCavityPressure; }
    bool ElectricPotential() const { return electricPotential; }
    bool Concentration() const { return concentration; }
    bool AcousticPressure() const { return acousticPressure; }
    bool Submodel() const { return submodel; }
    bool SubmodelStressBased() const { return submodelStressBased; }

    bool TemperatureField() const { return temperatureField; }
    bool VelocityField() const { return velocityField; }
    bool GeneralField() const { return generalField; }
    bool StressField() const { return stressField; }
    bool HardeningField() const { return hardeningField; }
    bool InitialStateField() const { return initialStateField; }
    bool MaterialAsgmtField() const { return materialAsgmtField; }

    bool FluidDensity() const { return fluidDensity; }
    bool FluidThermalEnergy() const { return fluidThermalEnergy; }
    bool FluidTurbulence() const { return fluidTurbulence; }
    bool FluidVelocity() const { return fluidVelocity; }

    bool SurfaceContact() const { return surfaceContact; }
    bool SelfContact() const { return selfContact; }
    bool ElasticFoundation() const { return elasticFoundation; }
    bool IncidentWave() const { return incidentWave; }
    bool CavityRadiation() const { return cavityRadiation; }
    bool AcousticImpedance() const { return acousticImpedance; }
    bool ActuatorSensor() const { return actuatorSensor; }
    bool RadiationAmbient() const { return radiationAmbient; }
    bool FilmCondition() const { return filmCondition; }
    bool ConcRadiationToAmbient() const { return concRadiationToAmbient; }
    bool ConcFilmCondition() const { return concFilmCondition; }
    bool CyclicSymmetry() const { return cyclicSymmetry; }
    bool StdXplCosimulation() const { return stdXplCosimulation; }
    bool ModelChange() const { return modelChange; }
    bool PressurePenetration() const { return pressurePenetration; }
    bool FluidStructCosimulation() const { return fluidStructCosimulation; }

    bool ConstraintEquation() const { return constraintEquation; }
    bool EmbeddedRegion() const { return embeddedRegion; }
    bool TieConstraint() const { return tieConstraint; }
    bool RigidBodyConstraint() const { return rigidBodyConstraint; }
    bool DisplayBodyConstraint() const { return displayBodyConstraint; }
    bool CouplingConstraint() const { return couplingConstraint; }
    bool ShellSolidCoupling() const { return shellSolidCoupling; }
    bool MPCConstraint() const { return mpcConstraint; }

    bool DiscreteFastener() const { return discreteFastener; }
    bool PointFastener() const { return pointFastener; }

    bool PointMassInertia() const { return pointMassInertia; }
    bool NonstructuralMass() const { return nonstructuralMass; }
    bool HeatCapacitance() const { return heatCapacitance; }
    bool SeamCrack() const { return seamCrack; }
    bool ContourIntegral() const { return contourIntegral; }
    bool XFEMCrack() const { return xfemCrack; }
    bool SpringToGround() const { return springToGround; }
    bool TwoPointSpring() const { return twoPointSpring; }

private:

    // Load tables
    static const attributeTable mechanicalLoadTable[];
    static const attributeTable thermalLoadTable[];
    static const attributeTable fluidLoadTable[];
    static const attributeTable electricalLoadTable[];
    static const attributeTable acousticLoadTable[];
    static const attributeTable massDiffusionLoadTable[];
    static const attributeTable otherLoadTable[];

    // BC tables
    //
    static const attributeTable mechanicalBCTable[];
    static const attributeTable fluidBCTable[];
    static const attributeTable otherBCTable[];

    // Field tables
    static const attributeTable mechanicalFieldTable[];
    static const attributeTable fluidFieldTable[];
    static const attributeTable otherFieldTable[];

    // Interaction tables
    static const attributeTable interactionTable[];
    static const attributeTable constraintTable[];
    static const attributeTable connectorTable[];

    // Adaptive mesh constraint tables
    //
    static const attributeTable adaptiveMeshConstraintTable[];

    // Engineering feature tables
    static const attributeTable enggFtrTable[];

    // Section Assignment Tables
    static const attributeTable sectionAssignmentTable[];

    // Category tables
    static const categoryTable loadTables[];
    static const categoryTable bcTables[];
    static const categoryTable fieldTables[];
    static const categoryTable interactionTables[];
    static const categoryTable constraintTables[];
    static const categoryTable connectorTables[];
    static const categoryTable enggFtrTables[];
    static const categoryTable sectionAssignmentTables[];
    static const categoryTable adaptiveMeshConstraintTables[];

    static const typeTable tables[];

    bool loads; // 0, 536
    bool bcs; // 1, 537
    bool fields; // 2, 538
    bool interactions; // 3, 539
    bool constraints; // 4, 540
    bool connectors; // 5, 541
    bool cnxEndPts; // 6, 542
    bool cnxAxes; // 7, 543
    bool cnxLabels; // 8, 544
    bool cnxTags; // 9, 545
    bool engineeringFeatures; // 10, 546
    bool sectionAssignments; // 11, 547
    bool adaptiveMeshConstraints; // 12, 548

    bool tasks; // 13, 549
    bool objectiveFunctions; // 14, 550
    bool optimizationConstraints; // 15, 551
    bool optimizationVariables; // 16, 552
    bool designResponses; // 17, 553
    bool geometricRestrictions; // 18, 554
    bool stopConditions; // 19, 555

    bool concentratedForce; // 20, 556
    bool moment; // 21, 557
    bool pressure; // 22, 558
    bool pipePressure; // 23, 559
    bool shellEdgeLoad; // 24, 560
    bool surfaceTraction; // 25, 561
    bool bodyForce; // 26, 562
    bool lineLoad; // 27, 563
    bool gravity; // 28, 564
    bool boltLoad; // 29, 565
    bool pegLoad; // 30, 566
    bool rotationalInertialLoad; // 31, 567
    bool coriolisForce; // 32, 568
    bool connectorForce; // 33, 569
    bool connectorMoment; // 34, 570
    bool inertiaRelief; // 35, 571
    bool fluidRefPressure; // 36, 572

    bool bodyHeatFlux; // 37, 573
    bool surfaceHeatFlux; // 38, 574
    bool concentratedHeatFlux; // 39, 575
    bool porDragBodyForce; // 40, 576
    bool concentratedPoreFluid; // 41, 577
    bool surfacePoreFluid; // 42, 578
    bool hydroFluidFlow; // 43, 579

    bool concentratedCharge; // 44, 580
    bool concentratedCurrent; // 45, 581
    bool surfaceCharge; // 46, 582
    bool surfaceCurrent; // 47, 583
    bool bodyCharge; // 48, 584
    bool bodyCurrent; // 49, 585
    bool surfaceCurrentDensity; // 50, 586
    bool bodyCurrentDensity; // 51, 587

    bool inwardVolAccel; // 52, 588

    bool bodyConcentrationFlux; // 53, 589
    bool surfaceConcentrationFlux; // 54, 590
    bool concentratedConcentrationFlux; // 55, 591

    bool displacement; // 56, 592
    bool velocity; // 57, 593
    bool acceleration; // 58, 594
    bool symmetry; // 59, 595
    bool connectorDisplacement; // 60, 596
    bool connectorVelocity; // 61, 597
    bool connectorAcceleration; // 62, 598

    bool fluidWallCondition; // 63, 599
    bool fluidInletOutlet; // 64, 600

    bool displacementAdaptiveMeshConstraint; // 65, 601
    bool velocityAdaptiveMeshConstraint; // 66, 602

    bool eulerianBC; // 67, 603
    bool eulerianMotionBC; // 68, 604
    bool temperature; // 69, 605
    bool massFlow; // 70, 606
    bool porePressure; // 71, 607
    bool fluidCavityPressure; // 72, 608
    bool electricPotential; // 73, 609
    bool magneticVectorPotentials; // 74, 610
    bool concentration; // 75, 611
    bool acousticPressure; // 76, 612
    bool submodel; // 77, 613
    bool submodelStressBased; // 78, 614

    bool temperatureField; // 79, 615
    bool saturationField; // 80, 616
    bool porePressureField; // 81, 617
    bool voidsRatioField; // 82, 618
    bool velocityField; // 83, 619
    bool generalField; // 84, 620
    bool stressField; // 85, 621
    bool stressGeoField; // 86, 622
    bool hardeningField; // 87, 623
    bool initialStateField; // 88, 624
    bool materialAsgmtField; // 89, 625

    bool fluidCavityPressField; // 90, 626
    bool fluidDensity; // 91, 627
    bool fluidThermalEnergy; // 92, 628
    bool fluidTurbulence; // 93, 629
    bool fluidVelocity; // 94, 630

    bool surfaceContact; // 95, 631
    bool selfContact; // 96, 632
    bool elasticFoundation; // 97, 633
    bool incidentWave; // 98, 634
    bool cavityRadiation; // 99, 635
    bool acousticImpedance; // 100, 636
    bool actuatorSensor; // 101, 637
    bool radiationAmbient;  // 102, 638
    bool concRadiationToAmbient; // 103, 639 
    bool filmCondition; // 104, 640
    bool concFilmCondition; // 105, 641
    bool cyclicSymmetry;  // 106, 642
    bool stdXplCosimulation; // 107, 643
    bool modelChange; // 108, 645
    bool pressurePenetration; // 109, 646
    bool fluidStructCosimulation; // 110, 647
    bool fluidCavity; // 111, 647
    bool fluidExchange; // 112, 648
    bool constraintEquation; // 113, 649
    bool embeddedRegion; // 114, 650
    bool tieConstraint; // 115, 651
    bool rigidBodyConstraint; // 116, 652
    bool displayBodyConstraint; // 117, 653
    bool couplingConstraint; // 118, 654
    bool shellSolidCoupling; // 119, 655
    bool mpcConstraint; // 120, 656
    bool adjustPointsConstraint; // 121, 657

    bool discreteFastener; // 122, 658
    bool pointFastener; // 123, 659
    bool assembledFastener; // 124, 660
    bool pointMassInertia; // 125, 661
    bool nonstructuralMass; // 126, 662
    bool heatCapacitance; // 127, 663
    bool seamCrack; // 128, 664
    bool contourIntegral; // 129, 665
    bool xfemCrack; // 130, 666
    bool springToGround; // 131, 667
    bool twoPointSpring; // 132, 668

    bool shapeTask; // 669
    bool topologyTask; // 670
    bool objectiveFunction; // 671
    bool optimizationConstraint; // 672
    bool optimizationVariable; // 673
    bool singleDesignResponse; // 674
    bool combinedDesignResponse; // 675
    bool localStopCondition; // 676
    bool drillControl; // 677
    bool fixedRegion; // 678
    bool frozenArea; // 679
    bool growth; // 680
    bool penetrationCheck; // 681
    bool shapeDemoldControl; // 682
    bool designDirection; // 683
    bool shapeMemberSize; // 684
    bool shapePlanarSymmetry; // 685
    bool shapePointSymmetry; // 686
    bool shapeRotationalSymmetry; // 687
    bool stampControl; // 688
    bool slideRegionControl; // 689
    bool topologyCyclicSymmetry; // 690
    bool topologyDemoldControl; // 691
    bool topologyMemberSize; // 692
    bool topologyPlanarSymmetry; // 693
    bool topologyPointSymmetry; // 694
    bool topologyRotationalSymmetry; // 695
    bool turnControl; // 696

    int scalarSymbolSize; // 164, 41; 700, 175
    int vectorSymbolSize; // 168, 42; 704, 176
    int faceSymbolDensity; // 172, 43; 708, 177
    int edgeSymbolDensity; // 176, 44; 712, 178
    double meshSymbolFraction; // 184, 23; 720, 90
    bool showFields; // 192, 728

public:
    static float MinSymbolSize() { return 1.35f; }
    static float MaxSymbolSize() { return 30.35f; }
    static float MinSymbolDensity() { return 1.0f; }
    static float MaxSymbolDensity() { return 7.75f; }
    static double MaxMeshSymbolFraction() { return 1.0; }
    static double MinMeshSymbolFraction() { return 0.0; }

    static int MinScaleSize() { return 1; }
    static int MaxScaleSize() { return 30; }

    static int MinScaleDensity() { return 1; }
    static int MaxScaleDensity() { return 10; }
};

#endif  // #ifdef sesCAttDisplayOptions_h