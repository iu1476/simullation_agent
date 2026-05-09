#ifndef omnFixedString_h
#define omnFixedString_h

// The omn_FixedString struct is meant to hold a constant C-string at a
// fixed address. All instances of this struct should be defined as:
//
// static const omn_FixedString name = { "string" };
//
// Since there is no way to enforce this rule within the C++ language,
// it is enforced by our checkFileInc script.
//
// A omn_FixedString can be used anywhere a const char* is required,
// including type-unsafe interfaces such as (...) and void*. However,
// beware that this is subject to the C++ rule of only one implicit,
// user-defined conversion. So, omn_FixedString cannot be passed to
// an interface which requires a type that converted from a const char*,
// unless an explicit cast is invoked.
//

struct omnFixedString {
    const char* str;
    operator const char*() const { return str; }
};

#endif // omn_FixedString_h
