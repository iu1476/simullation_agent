/* -*- mode: c++ -*- */
#ifndef gnwSocket_h
#define gnwSocket_h

//
// Includes
//

// begin local includes

//
// Forward declarations
//

class gnwNode;

//
// Class definition
//


class gnwSocket
{
public:

    // DNOTE: default ctor grounds all pointers
    gnwSocket(gnwNode* = 0);
    ~gnwSocket() {}

    void SetAll(gnwNode*);
    void SetNextBegin(gnwNode*);
    void SetNextVertex(gnwNode*);
    void SetNextEnd(gnwNode*);
    void SetNextOrdinal(gnwNode*);
    void SetNextCardinal(gnwNode*);
    void SetNextBool(gnwNode*);
    void SetNextColor(gnwNode*);
    void SetNextNormal(gnwNode*);
    void SetNextScalar(gnwNode*);
    void SetNextVector(gnwNode*);
    void SetNextTensor(gnwNode*);

    gnwNode* NextBegin()    const { return nextBegin; }
    gnwNode* NextVertex()   const { return nextVertex; }
    gnwNode* NextEnd()      const { return nextEnd; }
    gnwNode* NextOrdinal()  const { return nextOrdinal; }
    gnwNode* NextCardinal() const { return nextCardinal; }
    gnwNode* NextBool()     const { return nextBool; }
    gnwNode* NextColor()    const { return nextColor; }
    gnwNode* NextNormal()   const { return nextNormal; }
    gnwNode* NextScalar()   const { return nextScalar; }
    gnwNode* NextVector()   const { return nextVector; }
    gnwNode* NextTensor()   const { return nextTensor; }

private:

    gnwNode* nextBegin; // 0, 0
    gnwNode* nextVertex; // 8, 1
    gnwNode* nextEnd; // 16, 2

    gnwNode* nextOrdinal; // 24, 3
    gnwNode* nextCardinal; // 32, 4
    gnwNode* nextBool; // 40, 5
    gnwNode* nextColor; // 48, 6
    gnwNode* nextNormal; // 56, 7
    gnwNode* nextScalar; // 64, 8
    gnwNode* nextVector; // 72, 9
    gnwNode* nextTensor; // 80, 10


    /////////////////////
    // Hidden
    int operator==(const gnwSocket&) const;
    int operator!=(const gnwSocket&) const;
};

#endif  // #ifdef gnwSocket_h