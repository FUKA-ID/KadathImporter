/**
 * file: load_data_utilities.hh
 * author(s)/maintainer(s):
 *  Samuel David Tootle <tootle@itp.uni-frankfurt.de>
 *  Ludwig Jens Papenfort <papenfort@th.physik.uni-frankfurt.de>
 * License: GPL
 *
 * The following is a minimal header file to include the necessary enumerators
 * and function defintions that reflect those used by the exporters included in
 * the FUKA branch of Kadath.  This makes it possible to only need to compile
 * the Einstein Toolkit with the static libary stored in ${HOME_KADATH}/lib
 * without needing to include or compile with Kadath header files.  This is
 * especially important since features in FUKA require C++17, whereas, the
 * toolkit is primarily based on C++11/14. Therefore, this circumvents the need
 * to compile with C++17 when compiling the Einstein Toolkit.
 */
#pragma once
#include <array>
#include <vector>

// Every reader interpolates on several OpenMP threads, each with its own copy of the exporter (firstprivate). The
// copies need DEFAULT_KAD_MEM (FUKA include/memory.hpp: plain new/delete instead of Kadath's memory pools, which are
// not thread safe), with the same value in the library and in these translation units. KadathThorn defines it for
// every thorn that requires Kadath when the library has it (FUKA built with cmake -DKADATH_EXPORTER_ONLY=ON, see
// KadathThorn/src/detect.sh). The readers include this file after the Kadath headers, so a FUKA whose memory.hpp
// defines it itself passes as well.
#ifndef DEFAULT_KAD_MEM
#error "DEFAULT_KAD_MEM is not defined: use KadathThorn with a FUKA library built with -DKADATH_EXPORTER_ONLY=ON"
#endif

#ifndef _STANDALONE_
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>

// Start - New v2 definitions
template <typename reader_t, typename T>
void load_spacetime_data_pointwise(T& exported_vals,
                                   const size_t i,
                                   CCTK_ARGUMENTS) {
    DECLARE_CCTK_ARGUMENTS;
    DECLARE_CCTK_PARAMETERS;

    // FIXME this expects GXX to be conformally flat
    alp[i] = (puncture_lapse)
                 ? 1. / std::sqrt(exported_vals[reader_t::OUTPUT_VARS::G11])
                 : exported_vals[reader_t::OUTPUT_VARS::ALPHA];

    // we don't set beta
    betax[i] = 0;
    betay[i] = 0;
    betaz[i] = 0;

    gxx[i] = exported_vals[reader_t::OUTPUT_VARS::G11];
    gxy[i] = exported_vals[reader_t::OUTPUT_VARS::G12];
    gxz[i] = exported_vals[reader_t::OUTPUT_VARS::G13];
    gyy[i] = exported_vals[reader_t::OUTPUT_VARS::G22];
    gyz[i] = exported_vals[reader_t::OUTPUT_VARS::G23];
    gzz[i] = exported_vals[reader_t::OUTPUT_VARS::G33];

    kxx[i] = exported_vals[reader_t::OUTPUT_VARS::K11];
    kxy[i] = exported_vals[reader_t::OUTPUT_VARS::K12];
    kxz[i] = exported_vals[reader_t::OUTPUT_VARS::K13];
    kyy[i] = exported_vals[reader_t::OUTPUT_VARS::K22];
    kyz[i] = exported_vals[reader_t::OUTPUT_VARS::K23];
    kzz[i] = exported_vals[reader_t::OUTPUT_VARS::K33];
}

template <typename reader_t, typename T>
void load_NS_fluid_data_pointwise(T& exported_vals,
                                  const size_t i,
                                  CCTK_ARGUMENTS) {
    DECLARE_CCTK_ARGUMENTS;
    DECLARE_CCTK_PARAMETERS;
    int const npoints = cctk_lsh[0] * cctk_lsh[1] * cctk_lsh[2];

    rho[i] = exported_vals[reader_t::OUTPUT_VARS::RHO];
    eps[i] = exported_vals[reader_t::OUTPUT_VARS::EPS];
    press[i] = exported_vals[reader_t::OUTPUT_VARS::PRESS];

    vel[i] = exported_vals[reader_t::OUTPUT_VARS::VEL1];
    vel[i + npoints] = exported_vals[reader_t::OUTPUT_VARS::VEL2];
    vel[i + 2 * npoints] = exported_vals[reader_t::OUTPUT_VARS::VEL3];
}
#endif
// end V2 definitions