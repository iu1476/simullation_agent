/* -*- mode: c++ -*- */
#ifndef dsrKUtils_h
#define dsrKUtils_h


//
// Includes
//

// Begin local includes

// Forward declarations
class kbpCBeamProfile;
class gruProfileData;
class kseCSection;

//Utils for beam profile data 

gruProfileData* dsrKGetProfileDataFromProfile(const kbpCBeamProfile&, const kseCSection&); // calls new

gruProfileData* dsrKGetProfileDataFromArea(const float&); // calls new

#endif  // #ifdef dsrKUtils_h