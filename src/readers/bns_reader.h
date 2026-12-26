#ifndef _BNS_READER_H
#define _BNS_READER_H
#include "Configurator/config_binary.hpp"
#include "fuka_release.h"
#if FUKA_EXPORTERS_V3
#include "FUKA_Solvers/BNS_XCTS/utilities/BNS_XCTS_exporter.hpp"
#else
#include "Solvers/bns_xcts/bns_exporter.hpp"
#endif
#include "kadath_adapted.hpp"
#include "kadath_bin_ns.hpp"

#ifdef _STANDALONE_
#include <iostream>
#include "readers/load_data_utilities.h"
#else
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>
#include <readers/load_data_utilities.h>
#endif

namespace BNS_READER {
using config_t =
    Kadath::FUKA_Config::kadath_config_boost<Kadath::FUKA_Config::BIN_INFO>;
using reader_t = Kadath::FUKA_Solvers::CFMS_BNS_Exporter;

#ifdef _STANDALONE_
std::vector<reader_t::output_ary_t> bns_reader_interface(int const npoints,
                                                         double const* xx,
                                                         double const* yy,
                                                         double const* zz,
                                                         char const* filename);

#else
void bns_reader_interface(CCTK_ARGUMENTS);
#endif
}  // namespace BNS_READER
#endif
