#pragma once
#include <cmath>

// Polynomial from CHCoordGui. Inputs are decimal degrees, output is metres.
struct LV95 { double east, north; };
inline LV95 WGS84toLV95(double lat, double lon) {
    using std::pow;
    const double phi = lat * 3600.0;
    const double lambda = lon * 3600.0;
    double phiAux = (phi - 169028.66) / 10000.0;
    double lambdaAux = (lambda - 26782.5) / 10000.0;

    double north = 1200147.07
        + 308807.95 * phiAux
        + 3745.25 * pow(lambdaAux, 2)
        + 76.63 * pow(phiAux, 2)
        - 194.56 * pow(lambdaAux, 2) * phiAux
        + 119.79 * pow(phiAux, 3);

    double east = 2600072.37
        + 211455.93 * lambdaAux
        - 10938.51 * lambdaAux * phiAux
        - 0.36 * lambdaAux * pow(phiAux, 2)
        - 44.54 * pow(lambdaAux, 3);

    return { east, north };
}
