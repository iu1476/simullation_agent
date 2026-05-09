/* -*- mode: c++ -*- */
#ifndef bmgDraftGC_h
#define bmgDraftGC_h

// Begin local includes

#include <bmeTypes.h>
#include <g3dColor.h>

// End local includes

class bmgPDO;
class bmgMeshEditor;

class bmgDraftGC
{
public:

    bmgDraftGC();

    //////////////////////////////////////////////////////////////////////
    // Display Settings
    //
    // Defaults:
    //  Feature Angle : smg_DEFAULT_FEATURE_ANGLE (see smg_DisplayOptions.h) 
    //  EdgeDisplay : EdgeExterior
    //  HiddenDisplay : FALSE
    //  Element Labels : FALSE
    //  Node Labels : FALSE
    //  Element Normals : FALSE
    //  Shrink Elements : FALSE 
    //  Color : native mesh - cyan; orphan mesh - white
    //  Distinguish Backface : FALSE
    //  Mesh Edges In Shaded : TRUE
    //  Silhouette : FALSE
    //

    // Defaults
    void SetDefaults();

    // Get Functions
    bmeEdgeDisplayEnum  EdgeDisplay() const { return edge_display; }
    float FeatureAngle() const { return feature_angle; }
    bool MeshEdgesInShaded() const { return meshEdgesInShaded; }

    bool ShowNativeMesh() const { return show_native_mesh; }
    bool ShowSeeds() const { return show_seeds; }
    bool ShowMeshStackOrientation() const { return show_stack_orientation; }

    bool HiddenDisplay() const { return hidden_display; }

    bool ElementLabels() const { return show_elem_labels; }
    bool NodeLabels() const { return show_node_labels; }
	bool Nodes() const { return show_nodes; }

    // Following two are NYI
    bool ElementNormals() const { return show_elem_normals; }
    bool ShrinkElements() const { return shrink_elements; }

    g3dColor Color(int meshType) const;
    g3dColor BackColor() const { return _backcolor; }
    bool DistinguishBackFace() const { return distinguish_backface; }
    bool Silhouette() const { return silhouette; }

    // Set Functions
    void SetEdgeDisplay(bmeEdgeDisplayEnum ed) { edge_display = ed; }
    void SetFeatureAngle(float angle) { feature_angle = angle; }
    void SetMeshEdgesInShaded(bool tf) { meshEdgesInShaded = tf; }

    void SetShowNativeMesh(bool tf) { show_native_mesh = tf; }
    void SetShowSeeds(bool tf) { show_seeds = tf; }
    void SetShowMeshStackOrientation(bool tf) { show_stack_orientation = tf; }

    void SetHiddenDisplay(bool tf = true) { hidden_display = tf; }

    void SetElementLabels(bool tf = true) { show_elem_labels = tf; }
    void SetNodeLabels(bool tf = true) { show_node_labels = tf; }
	void SetNodes(bool tf = true) { show_nodes = tf; }

    // Following two are NYI
    void SetElementNormals(bool tf = true) { show_elem_normals = tf; }
    void SetShrinkElements(bool tf = true) { shrink_elements = tf; }

    void SetNativeColor(const g3dColor& color) { _nativecolor = color; }
    void SetOrphanColor(const g3dColor& color) { _orphancolor = color; }
    void SetBackColor(const g3dColor& color) { _backcolor = color; }
    void SetDistinguishBackFace(bool tf = true) { distinguish_backface = tf; }
    void SetSilhouette(bool tf = true) { silhouette = tf; }

    bool UseElemColorTable() const { return use_elem_color_table; }

private:

    // Friend classes
    friend class bmgPDO;
    friend class bmgMeshEditor;

    // Display
    bool hidden_display; // 0, 0

    float feature_angle; // 4, 1

    // Mesh Display
    bool show_native_mesh; // 8, 8
    bool show_seeds; // 9, 9
    bool show_stack_orientation; // 10, 10
    // Edge display
    bmeEdgeDisplayEnum edge_display; // 12, 3
    bool meshEdgesInShaded; // 16, 16

    bool show_elem_labels; // 17, 17
    bool show_node_labels; // 18, 18
    bool show_elem_normals; // 19, 19
    bool shrink_elements; // 20, 20
    bool distinguish_backface; // 21, 21
    bool silhouette; // 22, 22
	bool show_nodes;

    g3dColor _nativecolor; // 24, 6; 28, 7; 32, 8, 36, 9;
    g3dColor _orphancolor; // 40, 10; 44, 11; 48, 12; 52, 13
    g3dColor _backcolor; // 56, 14; 60, 15; 64, 16; 68, 17

    bool use_elem_color_table; // 72
    /////////////////////////
    // Hidden
    int operator==(const bmgDraftGC&) const;
    int operator!=(const bmgDraftGC&) const;
};

#endif /* bmgDraftGC_h */