/*   -*- mode: c++ -*-   */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: cnvCPostingData.h
// 
// Description:
//     data classes used to store cnv posting infor in the object store
//     
//

#ifndef cnvCPostingData_h
#define cnvCPostingData_h

// Begin local includes

#include <QString>
#include <typTypeTag.h>
#include <g3dTypes.h>
#include <idbUtils.h>
#include <sesCPostIdMap.h>
#include <sesCSymConst.h>

//
// Forward Declarations.
//
class cnvCBoundingBox;

//////// class cnvCPostData ////////
class cnvCPostingData
{

public:
    typedef sesCPostNameInfo::PostType PostType;

    // Destructor  -- virtual 
    virtual ~cnvCPostingData();

    PostType TypeTag() const { return postType; }

    // get data functions
    int Postid() const { return postid; }
    float X() const { return x; }
    float Y() const { return y; }
    QString PostName()const { return postName; }

    // set data functions
    void SetPostid(int _id) { postid = _id; }
    void SetX(float _x) { x = _x; }
    void SetY(float _y) { y = _y; }
    void SetPostName(const QString& _name) { postName = _name; }

    //
    // Equality operator.
    //
    virtual bool operator==(const cnvCPostingData&) const;
    bool operator!=(const cnvCPostingData&) const;

    virtual cnvCPostingData* Copy() const = 0;

    virtual void GetBoundingBox(cnvCBoundingBox&) const = 0;
    virtual bool IsIntersecting(cnvCBoundingBox&) const;

    //////////////////////////////////////////////
    //  The next two methods are used by the posting stack to set
    //  the x/y resolution.  It is called on construction of the posting stack
    //  and that should be the only call of the methods,

    static void SetXres(float _xres);
    static void SetYres(float _yres);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    cnvCPostingData* DeepCopy() const
    {
        return (cnvCPostingData*)DDBDeepCopyPtr(this, DynTypeId());
    }

    bool IsA(typTypeTag) const;

    // DDB persistence
    cnvCPostingData(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);


protected:
    // Constructors -- protected since just base for derived postings
    cnvCPostingData(PostType,
        int _id,
        const QString& _name,
        float _x,
        float _y);

    static float xres;
    static float yres;

private:
    int postid; // 8, 2
    PostType postType; // 12, 3
    float x; // 16, 4
    float y; // 20, 5
    QString postName; // 24, 3; 32, 4
private:
    clsUid m_ClsUid; // 40, 5
};


//////// class cnvCInvalidData ////////
//   --used for posting reference returns when no valid posting exists
class cnvCInvalidData : public cnvCPostingData
{

public:

    cnvCInvalidData();
    // Destructor  -- virtual 
    virtual ~cnvCInvalidData();
    //
    // Equality operator.
    //
    virtual bool operator==(const cnvCPostingData&) const;

    virtual cnvCPostingData* Copy()const;
    virtual void GetBoundingBox(cnvCBoundingBox&) const;
};

//////// class cnvCViewData ////////
class cnvCViewData : public cnvCPostingData
{

public:


    cnvCViewData(float width,
        float height,
        bool   maximized,
        bool   minimized,
        float iconX,
        float iconY,
        float iconWidth,
        float iconHeight,
        bool   borderVisible,
        bool   titleVisible,
        sesCTitleStyleConst tstyle,
        QString tstring,
        int postid,
        const QString& _name,
        float x,
        float y,
        bool overlayPlot);

    // Destructor  -- virtual 
    virtual ~cnvCViewData();

    // get data functions
    float Width() const { return width; }
    float Height() const { return height; }
    bool   BorderVisible() const { return borderVisible; }
    bool   TitleVisible() const { return titleVisible; }
    bool   isMaximized() const { return maximized; }
    bool   isMinimized() const { return minimized; }
    float IconX() const { return iconX; }
    float IconY() const { return iconY; }
    float IconWidth() const { return iconWidth; }
    float IconHeight() const { return iconHeight; }
    float RestoredX() const { return restoredX; }
    float RestoredY() const { return restoredY; }
    float RestoredWidth() const { return restoredWidth; }
    float RestoredHeight() const { return restoredHeight; }
    QString TitleString()const { return titleString; }
    sesCTitleStyleConst TitleStyle()const { return titleStyle; }
    bool   OverlayPlot() const { return overlayPlot; }


    // set data functions
    void SetWidth(float _w) { width = _w; }
    void SetHeight(float _h) { height = _h; }
    void SetBorderVisible(bool _v) { borderVisible = _v; }
    void SetTitleVisible(bool _v) { titleVisible = _v; }
    void SetMaximized(bool _m) { maximized = _m; }
    void SetMinimized(bool _m) { minimized = _m; }
    void SetIconX(float _x) { iconX = _x; }
    void SetIconY(float _y) { iconY = _y; }
    void SetIconWidth(float _w) { iconWidth = _w; }
    void SetIconHeight(float _h) { iconHeight = _h; }
    void SetRestoredX(float _x) { restoredX = _x; }
    void SetRestoredY(float _y) { restoredY = _y; }
    void SetRestoredWidth(float _w) { restoredWidth = _w; }
    void SetRestoredHeight(float _h) { restoredHeight = _h; }
    void SetTitleString(const QString& _str) { titleString = _str; }
    void SetTitleStyle(sesCTitleStyleConst _style) { titleStyle = _style.GetValue(); }
    void SetOverlayPlot(bool _p) { overlayPlot = _p; }

    //
    // Equality operator.
    //
    virtual bool operator==(const cnvCPostingData&) const;

    virtual cnvCPostingData* Copy()const;
    virtual void GetBoundingBox(cnvCBoundingBox&) const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    cnvCViewData* DeepCopy() const
    {
        return (cnvCViewData*)(this->cnvCPostingData::DeepCopy());
    }

    // DDB persistence
    cnvCViewData(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    float width; // 48, 12
    float height; // 52, 13
    bool   borderVisible; // 56
    bool   titleVisible; // 57
    bool   maximized; // 58
    bool   minimized; // 59
    float iconX; // 60, 15
    float iconY; // 64, 16
    float iconWidth; // 68, 17
    float iconHeight; // 72, 18
    float restoredX; // 76, 19
    float restoredY; // 80, 20
    float restoredWidth; // 84, 21
    float restoredHeight; // 88, 22
    sesCTitleStyleEnm titleStyle; // 92, 23
    QString titleString; // 96, 12; 104, 13
    bool   overlayPlot; // 112
private:
    clsUid m_ClsUid;

};



//////// class cnvCTextData ////////
class cnvCTextData
    : public cnvCPostingData
{
public:

    cnvCTextData(const QString& text,
        const QString& fnt,
        const QString& color,
        float red,
        float green,
        float blue,
        bool selected,
        int postid,
        const QString& _name,
        float x,
        float y);


    // Destructor  -- virtual 
    virtual ~cnvCTextData();

    // Get data functions
    QString Text() const;
    QString Fnt() const;
    QString Color() const;
    float Red() const { return red; }
    float Green() const { return green; }
    float Blue() const { return blue; }
    bool Selected() const { return selected; }


    // Set data functions
    void SetText(const QString& _t);
    void SetFnt(const QString& _f);
    void SetColor(const QString& _c);
    void SetRed(float _r) { red = _r; }
    void SetGreen(float _g) { green = _g; }
    void SetBlue(float _b) { blue = _b; }
    void SetSelected(bool _s) { selected = _s; }

    //
    // Equality operator.
    //
    virtual bool operator==(const cnvCPostingData&) const;

    virtual cnvCPostingData* Copy()const;
    virtual void GetBoundingBox(cnvCBoundingBox&) const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    /* todo
    cnvCTextData *             DeepCopy() const
    { return (cnvCTextData*)(this->cnvCPostingData::DeepCopy()); }
    */

private:
    QString text;
    QString fnt;
    QString color;
    float red;
    float green;
    float blue;
    bool selected;


};

//////// class cnvCLeadData ////////
class cnvCLeadData : public cnvCPostingData
{

public:

    cnvCLeadData(float x2,
        float y2,
        const QString& color,
        float red,
        float green,
        float blue,
        int linew,
        int lines,
        int postid,
        const QString& _name,
        float x,
        float y);

    // Destructor  -- virtual 
    virtual ~cnvCLeadData();

    // Get data functions
    float X2() const { return x2; }
    float Y2() const { return y2; }
    QString Color() const;
    float Red() const { return red; }
    float Green() const { return green; }
    float Blue() const { return blue; }
    int Linew() const { return (linew + 1); }
    int LineWidth() const { return linew; }
    int Lines() const { return lines; }

    g3dLineThicknessEnum LineThickness() const { return (g3dLineThicknessEnum)linew; }
    g3dLineStyleEnum     LineStyle()     const { return (g3dLineStyleEnum)lines; }

    // Set data functions
    void SetX2(float _x2) { x2 = _x2; }
    void SetY2(float _y2) { y2 = _y2; }
    void SetColor(const QString& _c);
    void SetRed(float _r) { red = _r; }
    void SetGreen(float _g) { green = _g; }
    void SetBlue(float _b) { blue = _b; }
    void SetLinew(int _lw) { linew = _lw; }
    void SetLines(int _ls) { lines = _ls; }

    //
    // Equality operator.
    //
    virtual bool operator==(const cnvCPostingData&) const;

    virtual cnvCPostingData* Copy()const;
    virtual void GetBoundingBox(cnvCBoundingBox&) const;
    virtual bool IsIntersecting(cnvCBoundingBox&) const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    /* todo
    cnvCLeadData *             DeepCopy() const
    { return (cnvCLeadData*)(this->cnvCPostingData::DeepCopy()); }
    */
private:
    float x2;
    float y2;
    QString color;
    float red;
    float green;
    float blue;
    int linew;
    int lines;
};

#endif /* cnvCPostingData_h */