/* -*- mode: c++ -*- */
#ifndef cnvKPostStk_h
#define cnvKPostStk_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//

#include <cnvCPostingData.h>
#include <cnvCBoundingBox.h>
#include <QString>
#include <cowList.h>
#include <cowArrayCOW.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <mdlRepository.h>
#include <typTypeTag.h>


//
// Forward delcarations
//
class cnvKPostStk;


//
// Class definition
//

// typedefs
COWARRAYCOW2_DECL(cnvCPostingData, cowVirtual)
COWLIST_DECL(cnvCPostingDataCOW, PostingListType)
typedef cowListInt IdListType;


class cnvKPostStk : public mdlRepository
{
    //    friend class med_PrintHandler;
public:

    // Constructors, Destructor

    cnvKPostStk();
    ~cnvKPostStk();

    //  Methods to manipulate entries in the Posting Stack some of the methods
    //  manipulate the entire entry such as Raise and Lower and others just
    //  modify the contents of the Posting info such as Move and Resize

    int
        Create(               // create new Post info entry and add to top of stack
            cnvCPostingData&
        );

    int
        Change(               // change a Post info entry in the stack
            cnvCPostingData&
        );

    int                  // Modify Post info entry for new x,y location
        Move(
            int     id,
            float   x,
            float   y
        );

    int                  // Ceck to see if size is 0, used for annotations
        CheckSize(
            int     id
        ) const;

    int                  // Delete Post info entry 
        Delete(
            int     id
        );

    int                  // Move Post info entry to top of stack
        Raise(
            int     id
        );

    int                  // Move Post info entry to bottom of stack
        Lower(
            int     id
        );

    int                  // Set State of Maximized flag
        Maximize(
            int     id
        );

    int                  // Set State of Minimized flag
        Minimize(
            int     id
        );

    int                  // Set State of Minimized flag
        Restore(
            int     id
        );

    int                  // Reset extensions associated with a post.
        Reset(
            int     id
        );

    int                  // Modify Post info entry for new x,y location
        setIconOrigin(
            int     id,
            float   x,
            float   y
        );

    int                  //Modify Post info entry for new h,w size and x,y loc
        setRestoreConfig(
            int     id,
            float   x,
            float   y,
            float   width,
            float   height
        );

    void                  // Save dimensions of maximized vp
        setMaxGeometry(
            float   x,
            float   y,
            float   width,
            float   height
        );

    void                  //save dimensions of minimized vp
        setMinGeometry(
            float   width,
            float   height
        );



    IdListType TextIDs() const;
    IdListType ArrowIDs() const;
    IdListType AnnoIDs() const;
    cowListString TextNames() const;
    cowListString ArrowNames() const;
    cowListString AnnoNames() const;
    /////////////////////////////////////////////////////////////////////
    //    canavs default attribute data member access functions

    int LineStyle() const { return lineStyle; }
    int LineWidth() const { return lineWidth; }
    QString Font() const { return font; }
    QString TextColor() const { return textColor; }
    QString ArrowColor() const { return arrowColor; }

    /////////////////////////////////////////////////////////////////////
    //    canavs default attribute data member set functions

    void SetLineStyle(int ls);
    void SetLineWidth(int lw);
    void SetFont(const QString& f);
    void SetTextColor(const QString& c);
    void SetArrowColor(const QString& c);
    void SendDefAttrMsg();
    int                  //Modify Post info entry for new h,w size and x,y loc
        Reconfig(
            int     id,
            float   x,
            float   y,
            float   width,
            float   height
        );

    int                  // Move Post info entry to top of stack
        ModifyViewDecorations(
            int  id,
            bool _bv,
            bool _tv,
            bool _op,
            QString _str,
            sesCTitleStyleConst _style
        );

    float
        GetWidth(
            int id
        ) const;

    float GetHeight(
            int id
        ) const;

    bool
        Valid(
            int id
        ) const;

    bool
        ValidVP(
            int id
        ) const;

    int
        GetStackDepth() const;

    int GetMaxId() const;

    int GetVpid(int idx) const;

    const cnvCPostingData& GetPosting(int id) const;

    const cnvCPostingData& Index(int slot) const;

    IdListType ViewIDs() const;

    cowListString ViewNames() const;


    static void GetRGB(const QString& c, float& r, float& g, float& b);

    const int minXsize; // 24, 6
    const int minYsize; // 28, 7
    const int motifMax; // 32, 8
    const float xres; // 36, 9
    const float yres; // 40, 10

    int FindSlot(int id) const;

    void SetCanvasHeight(float h) { cnvHeight = h; }

    float getScreenHeight() const { return screenHeight; }
    float getScreenWidth() const { return screenWidth; }
    /////////////////////////////////////////////////////////////////////
    //    Repository Methods
    //
    //    Member functions
    //
    //

    virtual mdlExtension* Copy() const;
    bool IsEmpty() const;



private:

    //
    // Data Memebers
    //
    PostingListType stk; // 48

    // create dummy entry for error returns
    cnvCInvalidData errorPost; // 80

    /////////////////////////////////////////////////////////////////////
    //    canavs default attribute data members

    int lineStyle; // 128, 32
    int lineWidth; // 132, 33
    QString font; // 136, 17; 144, 18
    QString textColor; // 152, 19; 160, 20
    QString arrowColor; // 168, 21; 176, 22

    float cnvHeight; // 184, 46
    float screenHeight; // 188, 47
    float screenWidth; // 192, 48

    float maxVpX; // 196, 49
    float maxVpY; // 200, 50
    float maxVpHeight; // 204, 51
    float maxVpWidth; // 208, 52
    float minVpHeight; // 212, 53
    float minVpWidth; // 216, 54


    /////////////////////////////////////////////////////////////////////
    //    canavs bounding box
    cnvCBoundingBox postBB; // 220

    // check if new BB invalidates canvas geometry
    bool BBok(const cnvCBoundingBox&) const;

    void ResetBB();


    //  private method used to check if need to enlarge the canvas 

    void
        CheckIfEnlarging(
            cnvCPostingData& post_info,
            float& dx,
            float& dy
        );

    //  private method used to enlarge the canvas also need to reposition
    //  the other postings accordingly
    void
        Enlarge(
            float dx,
            float dy
        );

};

#endif  // #ifdef cnvKPostStk_h