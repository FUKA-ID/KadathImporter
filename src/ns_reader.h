#ifndef _NS_READER_H
#define _NS_READER_H
#include "Configurator/config_bco.hpp"
#include "Solvers/ns_3d_xcts/ns_reader.hpp"
#include "kadath_adapted.hpp"
#include "kadath_adapted_bh.hpp"

#ifdef _STANDALONE_
#include "importer.h"
#include <iostream>
#else
#include <importer.h>
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>
#endif


namespace NS_READER {
  using config_t = Kadath::FUKA_Config::kadath_config_boost<Kadath::FUKA_Config::BCO_NS_INFO>;
  
  template<class eos_t>
  using reader_t = Kadath::FUKA_Solvers::CFMS_NS_Reader<eos_t, config_t, Kadath::Space_spheric_adapted>;
  void ns_reader_interface(CCTK_ARGUMENTS);

#ifndef _STANDALONE_
  template<class reader_t>
  void ns_interpolator_interface(reader_t& input_reader, CCTK_ARGUMENTS);
#else
  template<class reader_t>
  std::vector<reader_t::pointwise_ary_t> ns_interpolator_interface(int const npoints,
                                                          double const * xx, double const * yy, double const * zz,
                                                          char const * fn);
#endif
}
#endif
