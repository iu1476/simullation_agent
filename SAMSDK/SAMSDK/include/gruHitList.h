/* -*- mode: c++ -*- */
#ifndef gruHitList_h
#define gruHitList_h

//
// Includes
//

// begin local includes

#include <gruHitComparison.h>

enum gruHitType
{
    gru_InvalidHit,
    gru_GeomHit,
    gru_IPHit,
    gru_DatumHit,
    gru_FeatureHit,
    gru_RefPointHit,
    gru_AnnotationHit
};

//
// Forward declarations
//

class gdrASelector;

//
// Class definition
//


class gruHitList
{
public:

    gruHitList();
    ~gruHitList();

    /////////////////////
    // A Hit.
    class Hit
    {
    public:
        Hit(float zval = 0);
        virtual ~Hit();  // DNOTE: Unhighlight when destructor is called
        virtual Hit* Copy() const;
        virtual void Report(int highlightLevel);
        virtual void Highlight(bool tf, int highlightLevel);
        virtual bool HitDetected(gdrASelector&);
        virtual bool IsEqual(Hit& hit)const { return false; }
        virtual gruHitType GetType()const { return gru_InvalidHit; }

        int GetPriority() const { return priority; }
        void SetPickType(gruBasicPickType a, gruSpecificPickType b);

        float GetZ() { return zVal; }
        void SetHighlightNeeded(bool); // whether highlighting to be done
        bool HighlightNeeded()const; // whether highlighting to be done

    private:
        float zVal; // 8, 2
        bool highlightHits; // 12
        int priority; // 16, 4
    };

    /////////////////////
    // Basic management
    void Report();
    void Clear();
    void Prune();
    void Sync();
    void Deselect(gdrASelector&);

    /////////////////////
    // Mark and cycle control
    void Mark();
    void ClearFromMark();  // clears list from current mark.
    void SelectFirst();    // This will also disable cycling
    void SelectAll();      // This will also enable cycling

    // DNOTE: 
    // CycleForward:  returns false if cannot cycle forward anymore
    // CycleBackward: returns false if cannot cycle backward anymore
    //
    // The 'wrap' argument will cause the cycle to start over.
    bool CycleForward(bool wrap = false);
    bool CycleBackward(bool wrap = false);

    int GetNumHits() const;  // Returns the number of hits appended
                               // since the last Mark()
    int GetNumSelected() const; // Returns total number of selected 
                  // (highlighted) items on the list

    gruHitList::Hit* GetHit(int i) const;

    // Is selectall
    bool IsSelectAll() const { return selectAll; }

    /////////////////////
    // Append, Add a Hit.
    //
    // WARNING: DNOTE: The memory of the Hit is handed off here!
    //                 gruHitList will delete the Hit record.
    void Add(Hit*); // Zsorted.
    void Remove(Hit*);
    void Merge(gruHitList* hl);  // Moves hits from hl into this list.

    void SetHighlightLevel(int level) { highlightLevel = level; }
    void HighlightHits(bool tf) { highlightHits = tf; }

    bool CompareHits(Hit* hit1, Hit* hit2)const;

    struct Node
    {
        Node() :
            hit(nullptr),
            selected(false)
        {
            next = this;
            prev = this;
        }

        Hit* hit; // 0, 0
        bool selected; // 8
        Node* next; // 16, 2
        Node* prev; // 24, 3
    };


private:

    Node* head;  // 0, 0 list head (a dummy node)
    Node* tail;  // 8, 1 list tail (a dummy node)
    Node* mark;  // 16, 2 cycle limit
    Node* cur;   // 24, 3 current pointer used in cycling

    bool selectAll; // 32
    int nhits; // 36, 9

    int highlightLevel; // 40, 10
    bool highlightHits; // 44

    /////////////////////
    // Hidden
    gruHitList(const gruHitList&);
    gruHitList& operator=(const gruHitList&);
    int operator==(const gruHitList&) const;
    int operator!=(const gruHitList&) const;
};

#endif  // #ifdef gruHitList_h