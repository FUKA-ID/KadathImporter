#ifndef _NS_ISO_READER_H
#define _NS_ISO_READER_H
#include "Configurator/config_bco.hpp"
#include "Solvers/ns_isotropic/ns_isotropic_exporter.hpp"
#include "kadath_adapted_polar.hpp"


#ifdef _STANDALONE_
#include "readers/load_data_utilities.h"
#include <iostream>
#else
#include <readers/load_data_utilities.h>
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>
#endif

namespace NS_ISO_READER {
  using config_t = Kadath::FUKA_Config::kadath_config_boost<Kadath::FUKA_Config::BCO_ISO_NS_INFO>;
  using reader_t = Kadath::FUKA_Solvers::CFMS_NS_ISO_Exporter;

#ifdef _STANDALONE_
  std::vector<reader_t::pointwise_ary_t> ns_isotropic_reader_interface(int const npoints, char const * filename,
    double const * x, double const * y, double const * z);

#else
  void ns_isotropic_reader_interface(CCTK_ARGUMENTS);
  void ns_isotropic_reader__spherical_interface(CCTK_ARGUMENTS);
#endif
}
#endif
