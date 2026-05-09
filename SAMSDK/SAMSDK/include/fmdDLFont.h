// -*- Mode: C++ -*-
#ifndef fmdDLFont_h
#define fmdDLFont_h

#include <cowBtreeIntInt.h>

class fmdDLFont
{
public:

    // Constructor.
    fmdDLFont(uint fontId, void* context);

    // Destructor.
    ~fmdDLFont();

    // Returns a Display List ID for the given ucs4 character.
    uint GetID(uint ucs4);

    // Creates pending display lists.
    void CreatePendingDisplayLists();

private:

    bool CanRecordDL() const;
    uint NewDL(uint ucs4);
    void Draw(uint ucs4);
    void DrawBitmap(uint ucs4);
    void DrawGrayscale(uint ucs4);
    bool CheckContext() const;

private:

    uint m_FontId; // 0, 0
    void* m_Context; // 8, 1

    // Maps Unicode code points to display list IDs.
    cowBtreeIntInt m_CodePt; // 16

    // Stores ucs4 code points for display lists that couldn't be created
    // because some other display list recording was going on.
    cowBtreeIntInt m_Pending; // 32
};

#endif