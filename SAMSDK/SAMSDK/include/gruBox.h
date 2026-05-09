/* -*- mode: c++ -*- */
#ifndef gruBox_h
#define gruBox_h

//
// Includes
//

// begin local includes

//
// Forward declarations
//

class gdrRenderer;

//
// Class definition
//

class gruBox
{
public:

    gruBox(float wth, float hgt, float dpt);
    ~gruBox();

    void  DrawFill(gdrRenderer&) const;
    void  DrawWire(gdrRenderer&) const;

    float GetWidth()  const { return m_fWidth; }
    float GetHeight() const { return m_fHeight; }
    float GetDepth()  const { return m_fDepth; }

private:

    float m_fWidth;
    float m_fHeight;
    float m_fDepth;
};

#endif  // #ifdef gruBox_h