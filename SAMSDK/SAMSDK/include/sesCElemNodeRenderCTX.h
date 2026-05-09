/* -*- mode: c++ -*- */
#ifndef sesCElemNodeRenderCTX_h
#define sesCElemNodeRenderCTX_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <g3dTypes.h>
#include <QString>

//
// SECTION: Class definition
//

class sesCElemNodeRenderCTX
{
public:
    sesCElemNodeRenderCTX();
    sesCElemNodeRenderCTX(
        const bool  renderInWireframe,
        const QString& labelFont,
        const bool elemLabelUse,
        const QString elemLabelColorName,
        const bool faceLabelUse,
        const QString faceLabelColorName,
        const bool nodeLabelUse,
        const QString nodeLabelColorName,
        const bool nodeSymbolUse,
        const g3dMarkerEnum  nodeSymbolType,
        const QString nodeSymbolColorName,
        const g3dMarkerSizeEnum nodeSymbolSize,
        const bool constantNodeColorUse);
    ~sesCElemNodeRenderCTX();

    // Operators
    bool operator==(const sesCElemNodeRenderCTX&) const;
    bool operator!=(const sesCElemNodeRenderCTX&) const;

    // Build command based on differences with newCTX
    QString BuildCmd(const sesCElemNodeRenderCTX& newCTX) const;

    // Get methods
    inline bool RenderInWireframe() const;
    inline const QString& LabelFont() const;
    inline bool ElemLabelUse() const;
    inline const QString& ElemLabelColorName() const;
    inline bool FaceLabelUse() const;
    inline const QString& FaceLabelColorName() const;
    inline bool NodeLabelUse() const;
    inline const QString& NodeLabelColorName() const;
    inline bool NodeSymbolUse() const;
    inline g3dMarkerEnum NodeSymbolType() const;
    inline const QString& NodeSymbolColorName() const;
    inline g3dMarkerSizeEnum NodeSymbolSize() const;
    inline bool ConstantNodeColorUse() const;
    inline bool LabelOffsetUse() const;

    // Set methods
    inline void SetRenderInWireframe(const bool  value);
    inline void SetLabelFont(const QString& value);

    inline void SetElemLabelUse(const bool value);
    inline void SetElemLabelColorName(const QString value);

    inline void SetFaceLabelUse(const bool value);
    inline void SetFaceLabelColorName(const QString value);

    inline void SetNodeLabelUse(const bool value);
    inline void SetNodeLabelColorName(const QString value);

    inline void SetNodeSymbolUse(const bool value);
    inline void SetNodeSymbolType(const g3dMarkerEnum value);
    inline void SetNodeSymbolColorName(const QString value);
    inline void SetNodeSymbolSize(const g3dMarkerSizeEnum value);

    inline void SetConstantNodeColorUse(const bool value);

protected:

private:
    bool renderInWireframe; // 0, 0
    QString labelFont; // 8, 1; 16, 2

    bool elemLabelUse; // 24
    QString elemLabelColorName; // 32, 4; 40, 5

    bool faceLabelUse; // 48, 
    QString faceLabelColorName; // 56, 7; 64, 8

    bool nodeLabelUse; // 72,
    QString nodeLabelColorName; // 80, 10; 88, 11

    bool nodeSymbolUse; // 96
    g3dMarkerEnum nodeSymbolType; // 100, 25
    QString nodeSymbolColorName; // 104, 13; 112, 14
    g3dMarkerSizeEnum nodeSymbolSize; // 120, 30

    bool  constantNodeColorUse; // 124
};

//
// SECTION: Inlines
//

inline bool sesCElemNodeRenderCTX::RenderInWireframe() const
{
    return renderInWireframe;
}

inline const QString& sesCElemNodeRenderCTX::LabelFont() const
{
    return labelFont;
}

inline bool sesCElemNodeRenderCTX::ElemLabelUse() const
{
    return elemLabelUse;
}

inline const QString& sesCElemNodeRenderCTX::ElemLabelColorName() const
{
    return elemLabelColorName;
}

inline bool sesCElemNodeRenderCTX::FaceLabelUse() const
{
    return faceLabelUse;
}

inline const QString& sesCElemNodeRenderCTX::FaceLabelColorName() const
{
    return faceLabelColorName;
}

inline bool sesCElemNodeRenderCTX::NodeLabelUse() const
{
    return nodeLabelUse;
}

inline const QString& sesCElemNodeRenderCTX::NodeLabelColorName() const
{
    return nodeLabelColorName;
}

inline bool sesCElemNodeRenderCTX::NodeSymbolUse() const
{
    return nodeSymbolUse;
}

inline g3dMarkerEnum sesCElemNodeRenderCTX::NodeSymbolType() const
{
    return nodeSymbolType;
}

inline const QString& sesCElemNodeRenderCTX::NodeSymbolColorName() const
{
    return nodeSymbolColorName;
}

inline g3dMarkerSizeEnum sesCElemNodeRenderCTX::NodeSymbolSize() const
{
    return nodeSymbolSize;
}

inline bool sesCElemNodeRenderCTX::ConstantNodeColorUse() const
{
    return constantNodeColorUse;
}

inline bool sesCElemNodeRenderCTX::LabelOffsetUse() const
{
    if (!renderInWireframe && elemLabelUse && faceLabelUse)
        return true;
    else
        return false;
}

/////////////////////////////////////////////

inline void sesCElemNodeRenderCTX::SetRenderInWireframe(const bool value)
{
    renderInWireframe = value;
}

inline void sesCElemNodeRenderCTX::SetLabelFont(const QString& value)
{
    labelFont = value;
}

inline void sesCElemNodeRenderCTX::SetElemLabelUse(const bool value)
{
    elemLabelUse = value;
}

inline void sesCElemNodeRenderCTX::SetElemLabelColorName(const QString value)
{
    elemLabelColorName = value;
}

inline void
sesCElemNodeRenderCTX::SetFaceLabelUse(
    const bool value
)
{
    faceLabelUse = value;
}

inline void
sesCElemNodeRenderCTX::SetFaceLabelColorName(
    const QString value
)
{
    faceLabelColorName = value;
}

inline void
sesCElemNodeRenderCTX::SetNodeLabelUse(
    const bool value
)
{
    nodeLabelUse = value;
}

inline void
sesCElemNodeRenderCTX::SetNodeLabelColorName(
    const QString value
)
{
    nodeLabelColorName = value;
}

inline void
sesCElemNodeRenderCTX::SetNodeSymbolUse(
    const bool value
)
{
    nodeSymbolUse = value;
}

inline void
sesCElemNodeRenderCTX::SetNodeSymbolType(
    const g3dMarkerEnum value
)
{
    nodeSymbolType = value;
}

inline void
sesCElemNodeRenderCTX::SetNodeSymbolColorName(
    const QString value
)
{
    nodeSymbolColorName = value;
}

inline void
sesCElemNodeRenderCTX::SetNodeSymbolSize(
    const g3dMarkerSizeEnum value
)
{
    nodeSymbolSize = value;
}

inline void
sesCElemNodeRenderCTX::SetConstantNodeColorUse(
    const bool  value
)
{
    constantNodeColorUse = value;
}

#endif /* sesCElemNodeRenderCTX_h */