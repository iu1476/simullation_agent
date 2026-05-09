#ifndef sesCAttribColorMapCTX_h
#define sesCAttribColorMapCTX_h

//
// Begin local includes
//
#include <QString>
#include <cowListInt.h>
#include <cowListString.h>
#include <cowBtreeStringInt.h>
#include <omuPrimType.h>
#include <omuPrimStrDictionary.h>
#include <sesCEnums.h>
#include <utlBtreeString2Int.h>


class omiBlkBitVect;

class sesCAttribColorMapCTX
{
public:
    // Constructors/destructor
    sesCAttribColorMapCTX();
    ~sesCAttribColorMapCTX();

    sesCAttribColorMapCTX& operator=(const sesCAttribColorMapCTX&);
    bool operator==(const sesCAttribColorMapCTX&) const;

    sesCAttribColorMapTypeEnm Type() const { return mapType; }

    const cowBtreeStringInt& MapColorTree() const { return colorIdxs; }

    const cowListString& GetAttributes() const
    {
        return attributeNames;
    }

    const cowListString GetMapColorList() const
    {
        return mapColorList;
    }

    int MapColorIndex(const QString& color) const
    {
        return colorIdxs.ConstGet(color);
    }

    int NumAttributes() const
    {
        return attributeNames.Length();
    }

    //
    // Establishes an initial mapping a set of attributes
    void SetType(sesCAttribColorMapTypeEnm typ);
    void SetAttributes(sesCAttribColorMapTypeEnm typ,
        const cowListString& attribs);
    void ModifyAttributes(sesCAttribColorMapTypeEnm typ,
        const cowListString& attribs);

    //allows user to define color to use
    void SetAttributeColors(const QString& attrib,
        const QString& wireColor,
        const QString& fillEdgeColor,
        const QString& fillFaceColor,
        bool isActive);
    void SetDefaultAttributeColors(const QString& attrib,
        const QString& wireColor,
        const QString& fillEdgeColor,
        const QString& fillFaceColor,
        bool isActive);

    void SetAttributeActiveFlag(const QString& attrib,
        bool isActive);

    void SetDefaults(bool resetAutoColors);

    void AddAttribute(const QString& attrib);

    void AddAttribute(const QString& attrib,
        const QString& wireColor,
        const QString& fillEdgeColor,
        const QString& fillFaceColor,
        bool isActive);

    bool IsAttributeMember(QString attrib) const
    {
        return attributeNamesInCaps.IsMember(attrib.toUpper());
    }

    void GetAttributeColors(const QString& attrib,
        QString& wireColor,
        QString& fillEdgeColor,
        QString& fillFaceColor,
        bool& isActive) const;

    void GetAttributeColorIndices(const QString& attrib,
        int& wireColor,
        int& fillEdgeColor,
        int& fillFaceColor,
        bool& isActive) const;

    enum AttributeSortEnm 
    {
        NONE,
        ATTRIBUTE,
        ACTIVE,
        WIRE_COLOR,
        EDGE_COLOR,
        FACE_COLOR
    };
    cowListString GetSortedAttributes(
        sesCAttribColorMapCTX::AttributeSortEnm sortMethod) const;

    omuPrimStrDictionary*
        GetRequiredOverrides(const sesCAttribColorMapCTX&) const;
    omuPrimStrDictionary* GetDefaultOverrides();
    omuPrimStrDictionary* GetOverrides() const;
    omuPrimStrDictionary* GetAllAttributes() const;

    QString AttribAutoColor(const QString& attrib) const;
    void ApplyDefaultOverrides();
    void ClearDefaultOverrides();

    void DumpCTX(const char* title) const;
private:
    int CheckMapColorIndex(const QString& color);
    bool IsDefaultMap();
    void PopulateDefaultAttrib(const QString& attrib);
    void ClearAttributes();

    sesCAttribColorMapTypeEnm mapType; // 0
    cowBtreeStringInt colorIdxs; // 8
    cowListString mapColorList; // 24, 6

    // attributes
    cowListString attributeNames; // 56, 14
    utlBtreeString2Int attributeNamesInCaps; // 88 
    cowListInt faceColorIdxs; // 104, 26 same as wireColorIndex
    cowListInt edgeColorIdxs; // 136, 34
    cowListInt attributeActive; // 168, 42 ON or OFF
    cowListInt attributeOverride;  // 200, 50 Override ON or OFF

    // default overrides
    cowListString default_attributeNames; // 232, 58
    utlBtreeString2Int default_attributeNamesInCaps; // 264, 66
    cowListInt default_faceColorIdxs; // 280, 70
    cowListInt default_edgeColorIdxs; // 312, 78
    cowListInt default_attributeActive; // 344, 86

    //previous used auto colors
    cowListString used_autoColors; // 376, 94


};

COWBTREE_DECL(QString, sesCAttribColorMapCTX, sesCAttribColorMapCTXTree);

#endif
