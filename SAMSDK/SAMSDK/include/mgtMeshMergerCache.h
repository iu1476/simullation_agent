/* -*- mode: c++ -*- */
#ifndef mgtMeshMergerCache_h
#define mgtMeshMergerCache_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// Begin local includes

#include <omiSingleton.h>

//
// Constants
//
class mgtMeshMerger;

//
// Class definition
//



class mgtMeshMergerCache : public omiSingleton<mgtMeshMergerCache>
{
    friend class omiSingleton<mgtMeshMergerCache>;
public:

    // Constructors, Destructor

    mgtMeshMergerCache();
    ~mgtMeshMergerCache();

    void ClearData();

    void SetMeshMerger(mgtMeshMerger* this_merger);
    void SetPreviewNodeMergingDone(bool flag) { previewNodeMergingDone = flag; }

    mgtMeshMerger* GetMeshMerger() const { return merger; }
    bool PreviewNodeMergingDone() const { return previewNodeMergingDone; }

protected:

private:

    mgtMeshMerger* merger; // 0, 0
    bool previewNodeMergingDone; // 8

    // operators - not implemented
    mgtMeshMergerCache& operator=(const mgtMeshMergerCache&);
    bool operator==(const mgtMeshMergerCache&) const;
    bool operator!=(const mgtMeshMergerCache&) const;

};

#endif  // #ifdef mgtMeshMergerCache_h