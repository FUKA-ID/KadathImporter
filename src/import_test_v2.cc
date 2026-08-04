#include <array>
#include <iostream>
#include <string>
#include <vector>
#include "importer_dep.h"
#include "mpi.h"

int main(int argc, char** argv) {
    // initialize MPI
    int rc = MPI_Init(&argc, &argv);
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <filename> <id_type>"
                  << std::endl;
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    char const* filename = argv[1];
    char const* id_type = argv[2];

    if (rc != MPI_SUCCESS) {
        std::cerr << "Error starting MPI" << std::endl;
        MPI_Abort(MPI_COMM_WORLD, rc);
    }

    int const npoints = 1000;
    std::vector<double> xx(npoints), yy(npoints), zz(npoints);

    double plim = 30.;
    double mlim = -30.;

    double dx = (plim - mlim) / npoints;
    double dy = (plim - mlim) / npoints;
    double dz = (plim - mlim) / npoints;

    for (int i = 0; i < npoints; ++i) {
        xx[i] = mlim + i * dx;
        yy[i] = mlim + i * dy;
        zz[i] = mlim + i * dz;
        // std::cout << xx[i] << std::endl;
    }
    KadathImporter(npoints, id_type, xx, yy, zz, filename);
    MPI_Finalize();
    return 0;
}
