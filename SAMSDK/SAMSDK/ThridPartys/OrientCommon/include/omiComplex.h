/* -*- mode: c++ -*- */
#ifndef omiComplex_h
#define omiComplex_h
//
// Includes
//

// Begin local includes

//
// Class definition
//

class omiComplex
{

public:

    enum Form { CARTESIAN, POLAR };

    omiComplex() : form(CARTESIAN), comp1(0.0), comp2(0.0) {}
    omiComplex(double c1, double c2 = 0.0, Form f = CARTESIAN)
        : form(f), comp1(c1), comp2(c2) {}
    ~omiComplex() {}

    bool operator==(const omiComplex&) const;
    bool operator!=(const omiComplex& object) const
    {
        return (!operator==(object));
    }

    double Real() const
    {
        return ((form == CARTESIAN) ? comp1 : ConvertedReal());
    }
    double Imag() const
    {
        return ((form == CARTESIAN) ? comp2 : ConvertedImag());
    }

    double Modulus() const
    {
        return ((form == POLAR) ? comp1 : ConvertedModulus());
    }
    double Argument() const
    {
        return ((form == POLAR) ? comp2 : ConvertedArgument());
    }

    Form DataForm() const { return (form); }

protected:

    double ConvertedReal() const;
    double ConvertedImag() const;

    double ConvertedModulus() const;
    double ConvertedArgument() const;

private:

    Form   form;			// data form
    double comp1;			// a in a+bi or r in re^thetai
    double comp2;			// b in a+bi or theta in re^thetai

};

#endif  // omi_complex_h