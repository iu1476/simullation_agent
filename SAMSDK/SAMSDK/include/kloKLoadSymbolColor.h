/* -*- mode: c++ -*- */
#ifndef kloKLoadSymbolColor_h
#define kloKLoadSymbolColor_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kloKLoadSymbolColor.h
//
// Description:
//
//


//
// Includes
//

// begin local includes

#include <omiSingleton.h>
#include <g3dColor.h>


class kloKLoadSymbolColor : public omiSingleton<kloKLoadSymbolColor>
{
    friend class omiSingleton<kloKLoadSymbolColor>;

public:

    ~kloKLoadSymbolColor();

    const g3dColor& HighlightColor() const { return highlightColor; }

    const g3dColor& ConcForceColor(bool hilite) const;
    const g3dColor& MomentColor(bool hilite) const;
    const g3dColor& PressureColor(bool hilite) const;
    const g3dColor& ShellEdgeLoadColor(bool hilite) const;
    const g3dColor& SurfaceTractionColor(bool hilite) const;
    const g3dColor& ConcentratedHeatFluxColor(bool hilite) const;
    const g3dColor& SurfaceHeatFluxColor(bool hilite) const;
    const g3dColor& SurfaceConcentrationFluxColor(bool hilite) const;
    const g3dColor& SurfacePoreFluidColor(bool hilite) const;
    const g3dColor& HydroFluidFlowColor(bool hilite) const;
    const g3dColor& ConcentratedChargeColor(bool hilite) const;
    const g3dColor& ConcentratedCurrentColor(bool hilite) const;
    const g3dColor& ConcentratedConcentrationFluxColor(bool hilite) const;
    const g3dColor& ConcentratedPoreFluidColor(bool hilite) const;
    const g3dColor& InwardVolAccelColor(bool hilite) const;
    const g3dColor& SurfaceChargeColor(bool hilite) const;
    const g3dColor& SurfaceCurrentColor(bool hilite) const;
    const g3dColor& BodyChargeColor(bool hilite) const;
    const g3dColor& BodyCurrentColor(bool hilite) const;
    const g3dColor& RotationalInertialColor(bool hilite) const;
    const g3dColor& ConnectorForceColor(bool hilite) const;
    const g3dColor& ConnectorMomentColor(bool hilite) const;
    const g3dColor& InertiaReliefColor(bool hilite) const;
    const g3dColor& CoriolisForceColor(bool hilite) const;
    const g3dColor& SubmodelStressBasedColor(bool hilite) const;
    const g3dColor& SubstructureLoadColor(bool hilite) const;
    const g3dColor& BodyCurrentDensityColor(bool hilite) const;
    const g3dColor& SurfaceCurrentDensityColor(bool hilite) const;
    const g3dColor& PorDragBodyForceColor(bool hilite) const;
    const g3dColor& DefaultColor(bool hilite) const;

private:

    kloKLoadSymbolColor();

    g3dColor highlightColor; // 0
    g3dColor defaultColor; // 16, 4
    g3dColor concForceColor; // 32, 8
    g3dColor momentColor; // 48, 12
    g3dColor pressureColor; // 64, 16
    g3dColor shellEdgeLoadColor; // 80, 20
    g3dColor surfaceTractionColor; // 96, 24
    g3dColor concentratedHeatFluxColor; // 112, 28
    g3dColor surfaceHeatFluxColor; // 128, 32
    g3dColor surfaceConcentrationFluxColor; // 144, 36
    g3dColor surfacePoreFluidColor; // 160, 40
    g3dColor hydrofluidflowColor; // 176, 44
    g3dColor concentratedchargeColor; // 192, 48
    g3dColor concentratedcurrentColor; // 208, 52
    g3dColor concentratedconcentrationfluxColor; // 224, 56
    g3dColor concentratedporefluidColor; // 240, 60
    g3dColor inwardvolaccelColor; // 256, 64
    g3dColor surfacechargeColor; // 272, 68
    g3dColor surfacecurrentColor; // 288, 72
    g3dColor bodychargeColor; // 304, 76
    g3dColor bodycurrentColor; // 320, 80
    g3dColor rotationalinertialColor; // 336, 84
    g3dColor coriolisForceColor; // 352, 88
    g3dColor connectorForceColor; // 368, 92
    g3dColor connectorMomentColor; // 384, 96
    g3dColor inertiaReliefColor; // 400, 100
    g3dColor submodelStressBasedColor; // 416, 104
    g3dColor substructureLoadColor; // 432, 108
    g3dColor bodycurrentDensityColor; // 448, 112
    g3dColor surfacecurrentDensityColor;  // 464, 116
    g3dColor porDragBodyForceColor; // 480, 120
};

#endif