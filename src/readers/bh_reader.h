#ifndef _BH_READER_H
#define _BH_READER_H
#include "Configurator/config_bco.hpp"
#include "fuka_release.h"
#if FUKA_EXPORTERS_V3
#include "FUKA_Solvers/BH_XCTS/utilities/BH_XCTS_exporter.hpp"
#else
#include "Solvers/bh_3d_xcts/bh_exporter.hpp"
#endif
#include "kadath_adapted.hpp"
#include "kadath_adapted_bh.hpp"

#ifdef _STANDALONE_
#include <iostream>
#include "readers/load_data_utilities.h"
#else
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>
#include <readers/load_data_utilities.h>
#endif

namespace BH_READER {
using config_t =
    Kadath::FUKA_Config::kadath_config_boost<Kadath::FUKA_Config::BCO_BH_INFO>;
using reader_t = Kadath::FUKA_Solvers::CFMS_BH_Exporter;

#ifdef _STANDALONE_
std::vector<reader_t::output_ary_t> bh_reader_interface(
    int const npoints,
    double const* xx,
    double const* yy,
    double const* zz,
    char const* fn,
    double const interpolation_offset,
    int const interp_order,
    double const delta_r_rel);
#else
void bh_reader_interface(CCTK_ARGUMENTS);
#endif
}  // namespace BH_READER
#endif
