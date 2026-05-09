// -*- Mode: C++ -*-
#ifndef fspFontDatabase_h
#define fspFontDatabase_h
// Begin local includes
#include <fspFontFactory.h>
#include <fspFontDescription.h>
#include <fspTextFont.h>
#include <cowListString.h>
#include <cowListInt.h>
#include <omiSingleton.h>

class fspFontDatabase : public omiSingleton<fspFontDatabase>
{
    friend class omiSingleton<fspFontDatabase>;
public:

    // Returns a list with descriptions of all fonts in the system.
    fspListFontDescription GetFontList();

    // Tries to match a font description against known fonts. If a match
    // is found, returns true and stores the result in best_match;
    // otherwise returns false. The algorithm approximates the CSS
    // recommendation for font matching. It also does font substitution
    // among similar font families (eg. Arial for Helvetica).
    bool MatchFont(fspFontDescription fd, fspFontDescription* best_match);

    // Returns font for the given description. The description must match
    // one of the known fonts exactly, otherwise, an empty pointer is returned.
    fspTextFontPtr GetFont(const fspFontDescription& fd);

public:
    // A general utility, factored out for testing purposes
    static bool MatchFont(
        fspListFontDescription candidates,
        fspFontDescription fd,
        fspFontDescription* best_match
    );

private:
    fspFontDatabase();

    // Font discovery
    void GetFontsFromSAMPath(const char* envName, const char* subdir);
    void GetFontsFromPath(const char* path, const char* subdir = "");
    bool GetFontsFromDirectory(const char* directory, bool recurse);
    void GetFontsFromFile(const char* file);
    void GetFontsFromFontsDir(const char* directory);
    void GetSystemFonts();
    void SynthetizeBoldItalic();
    void ParseFontsDirFile(const QString& filename, cowListString* files, cowListInt* faceInds, cowListString* descs) const;
    bool SupportedFileFormat(const QString& filename) const;
    bool IsTrueType(const QString& filename) const;
    void AddFontFromFile(const fspFontDescription& desc, const QString& filename, int faceIndex);

    bool GetFontInfo(const char* fileName, int faceIndex, fspFontDescription* desc) const;
    void Dump() const;

    // Font matching
    static void GetFontsWithFamilyName(const QString& familyName, const fspListFontDescription& fonts, fspListFontDescription* fd);
    static void GetFontsWithNativeSlant(int slant, const fspListFontDescription& fonts, fspListFontDescription* fd);
    static void GetFontsWithNativeWeight(int weight, const fspListFontDescription& fonts, fspListFontDescription* fd);
    static void GetFontsWithNativeWidth(int width, const fspListFontDescription& fonts, fspListFontDescription* fd);
    static void MatchFontsWithWeight(int weight, const fspListFontDescription& fonts, fspListFontDescription* fd);
    static void MatchFontsWithWidth(int weight, const fspListFontDescription& fonts, fspListFontDescription* fd);
    static cowListString GetEquivalentFamilyNames(const QString& familyName);

private:
    fspBtreeFontDescription2Factory m_Fonts; // 0
    fspListFontDescription m_FontList; // 32
};

#endif