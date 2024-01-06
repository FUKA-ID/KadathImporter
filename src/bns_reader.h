#ifndef _BNS_READER_H
#define _BNS_READER_H
#include "Configurator/config_binary.hpp"
#include "Solvers/bns_xcts/bns_exporter.hpp"
#include "kadath_adapted.hpp"
#include "kadath_bin_ns.hpp"

#ifdef _STANDALONE_
#include "importer.h"
#include <iostream>
#else
#include <importer.h>
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>
#endif


namespace BNS_READER {
  using config_t = Kadath::FUKA_Config::kadath_config_boost<Kadath::FUKA_Config::BIN_INFO>;
  
  template<class eos_t>
  using reader_t = Kadath::FUKA_Solvers::CFMS_BNS_Exporter<eos_t, config_t, Kadath::Space_bin_ns>;
  void bns_reader_interface(CCTK_ARGUMENTS);

#ifndef _STANDALONE_
  template<class reader_t>
  void bns_interpolator_interface(reader_t& input_reader, CCTK_ARGUMENTS);
#else
  template<class reader_t>
  std::vector<reader_t::pointwise_ary_t> bns_interpolator_interface(int const npoints,
                                                          double const * xx, double const * yy, double const * zz,
                                                          char const * fn);
#endif
}
#endif
