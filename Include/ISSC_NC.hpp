#ifndef ISSC_NC_HPP
#define ISSC_NC_HPP

#include "Complex.hpp"
#include "Matrix.hpp"
#include "NumericalDifferentiation.hpp"
#include "Root.hpp"

class ISSC_NC : public Complex,
                public Matrix,
                public RootFinder,
                public NumericalDifferentiation
{
public:
    ISSC_NC();
    ~ISSC_NC() override;
};

#endif
