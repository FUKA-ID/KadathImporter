#ifndef _BBH_READER_H
#define _BBH_READER_H
#include "Configurator/config_binary.hpp"
#include "Solvers/bbh_xcts/bbh_exporter.hpp"
#include "kadath_adapted.hpp"
#include "kadath_bin_bh.hpp"
#ifdef _STANDALONE_
#include "importer.h"
#include <iostream>
#else
#include <importer.h>
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>
#endif

namespace BBH_READER {
  using config_t = Kadath::FUKA_Config::kadath_config_boost<Kadath::FUKA_Config::BIN_INFO>;
  using reader_t = Kadath::FUKA_Solvers::CFMS_BBH_Exporter<config_t, Kadath::Space_bin_bh>;
  using ary_t = std::array<double, reader_t::OUTPUT_VARS::NUM_OUTPUT_VARS>;

#ifdef _STANDALONE_
  std::vector<reader_t::pointwise_ary_t> bbh_reader_interface(int const npoints,
                                                          double const * xx, double const * yy, double const * zz,
                                                          char const * fn,
                                                          double const interpolation_offset, int const interp_order,
                                                          double const delta_r_rel);
#else
  void bbh_reader_interface(CCTK_ARGUMENTS);
#endif
}
#endif
