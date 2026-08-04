/*
 * Copyright 2024
 * This file is part of the KADATH library and published under
 * https://arxiv.org/abs/2103.09911
 *
 * Author:
 * Samuel D. Tootle <tootle@itp.uni-frankfurt.de>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#include "ns_isotropic_reader.h"
#ifdef _OPENMP
#include <omp.h>
#endif

namespace NS_ISO_READER {
#ifdef _STANDALONE_
std::vector<reader_t::output_ary_t> ns_isotropic_reader_interface(
    int const npoints,
    double const* xx,
    double const* yy,
    double const* zz,
    char const* filename) {

    std::string ifilename{filename};
    reader_t input_reader(ifilename);
    std::vector<reader_t::output_ary_t> all_data(npoints);

#pragma omp parallel for firstprivate(input_reader)
    for (auto i = 0; i < npoints; ++i) {
        all_data[i] =
            std::move(input_reader.export_pointwise(xx[i], yy[i], zz[i]));
    }
    return all_data;
}
#else
void ns_isotropic_reader_interface(CCTK_ARGUMENTS) {
    DECLARE_CCTK_ARGUMENTS;
    DECLARE_CCTK_PARAMETERS;

    std::string ifilename{filename};
    int const npoints = cctk_lsh[0] * cctk_lsh[1] * cctk_lsh[2];

    reader_t input_reader(ifilename);
#pragma omp parallel for firstprivate(input_reader)
    for (auto i = 0; i < npoints; ++i) {
        auto data = std::move(input_reader.export_pointwise(x[i], y[i], z[i]));
        load_spacetime_data_pointwise<reader_t>(data, i, CCTK_PASS_CTOC);
        load_NS_fluid_data_pointwise<reader_t>(data, i, CCTK_PASS_CTOC);
    }
}

void ns_isotropic_reader__spherical_interface(CCTK_ARGUMENTS) {
    DECLARE_CCTK_ARGUMENTS;
    DECLARE_CCTK_PARAMETERS;

    std::string ifilename{filename};
    int const npoints = cctk_lsh[0] * cctk_lsh[1] * cctk_lsh[2];

    reader_t input_reader(ifilename);
#pragma omp parallel for firstprivate(input_reader)
    for (auto i = 0; i < npoints; ++i) {
        auto data = std::move(
            input_reader.export_pointwise__spherical(x[i], y[i], z[i]));
        load_spacetime_data_pointwise<reader_t>(data, i, CCTK_PASS_CTOC);
        load_NS_fluid_data_pointwise<reader_t>(data, i, CCTK_PASS_CTOC);
    }
}
#endif
}  // namespace NS_ISO_READER
