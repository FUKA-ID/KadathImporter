#ifndef _BBH_READER_H
#define _BBH_READER_H
#include "Configurator/config_binary.hpp"
#include "fuka_release.h"
#if FUKA_EXPORTERS_V3
#include "FUKA_Solvers/BBH_XCTS/utilities/BBH_XCTS_exporter.hpp"
#else
#include "Solvers/bbh_xcts/bbh_exporter.hpp"
#endif
#include "kadath_adapted.hpp"
#include "kadath_bin_bh.hpp"

#ifdef _STANDALONE_
#include <iostream>
#include "readers/load_data_utilities.h"
#else
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>
#include <readers/load_data_utilities.h>
#endif

namespace BBH_READER {
using config_t =
    Kadath::FUKA_Config::kadath_config_boost<Kadath::FUKA_Config::BIN_INFO>;
using reader_t = Kadath::FUKA_Solvers::CFMS_BBH_Exporter;

#ifdef _STANDALONE_
std::vector<reader_t::output_ary_t> bbh_reader_interface(
    int const npoints,
    double const* xx,
    double const* yy,
    double const* zz,
    char const* filename,
    double const interpolation_offset,
    int const interp_order,
    double const delta_r_rel);
#else
void bbh_reader_interface(CCTK_ARGUMENTS);
#endif
}  // namespace BBH_READER
#endif
