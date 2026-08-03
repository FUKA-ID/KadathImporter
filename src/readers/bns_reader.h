#ifndef _BNS_READER_H
#define _BNS_READER_H
#include "Configurator/config_binary.hpp"
#include "Solvers/bns_xcts/bns_exporter.hpp"
#include "kadath_adapted.hpp"
#include "kadath_bin_ns.hpp"

#ifdef _STANDALONE_
#include "readers/load_data_utilities.h"
#include <iostream>
#else
#include <readers/load_data_utilities.h>
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>
#endif

namespace BNS_READER {
  using config_t = Kadath::FUKA_Config::kadath_config_boost<Kadath::FUKA_Config::BIN_INFO>;
  using reader_t = Kadath::FUKA_Solvers::CFMS_BNS_Exporter;

#ifdef _STANDALONE_
  std::vector<reader_t::pointwise_ary_t> bns_reader_interface(int const npoints, char const * filename,
    double const * x, double const * y, double const * z);

#else
  void bns_reader_interface(CCTK_ARGUMENTS);
#endif
}
#endif
